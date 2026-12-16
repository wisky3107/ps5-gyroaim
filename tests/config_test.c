/* SPDX-License-Identifier: GPL-3.0-or-later
 *
 * config_test.c - the settings in force for a game, built on the host.
 *
 * It exists because of a bug it would have caught, reported from a console:
 * a game was launched, the page showed that game's id, and the settings in
 * use were the previous game's. Two faults, both in the same few lines.
 *
 * A game's profile was loaded straight over whatever was already live, so
 * every key the profile did not name kept the last game's value. Profiles
 * written by older builds name fewer keys with every setting added since, so
 * the leak widened with each release. And a game with no profile at all kept
 * the previous game's settings entirely, then saved them over the general
 * ones the next time anything changed.
 *
 * There is no console here and none is needed: the layering is ordinary file
 * reading, and GA_DIR points at a temporary directory for the duration.
 */
#include "../payload/config.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <math.h>

static int failures;

static void check(const char *what, int ok, double got, double want)
{
    if (ok) {
        printf("  ok   %-52s %g\n", what, got);
        return;
    }
    printf("  FAIL %-52s got %g, wanted %g\n", what, got, want);
    failures++;
}

static void write_file(const char *path, const char *body)
{
    FILE *f = fopen(path, "w");

    if (!f) {
        printf("  cannot write %s\n", path);
        exit(1);
    }
    fputs(body, f);
    fclose(f);
}

int main(void)
{
    ga_config_t c;
    char path[GA_PATH_MAX];

    mkdir(GA_DIR, 0777);

    /* The general settings: a complete file, as the service writes them. */
    ga_config_defaults(&c);
    c.max_turn = 300.0f;
    c.strength[GA_SRC_YAW] = 2.0f;
    c.full_angle[GA_SRC_YAW] = 20.0f;
    c.activation = GA_ACT_ALWAYS;
    ga_config_save(&c, GA_CONFIG_PATH);

    /* One game with a full profile of its own. */
    write_file(GA_DIR "/PPSA00001.txt",
               "max_turn=90.0\nstrength_yaw=1.55\nfull_angle_yaw=30.0\n"
               "activation=0\nread_yaw=1\nroute_yaw_lx=-1\n");

    /* And one with a sparse profile, as an older build would have left it:
     * it names the condition and nothing else. */
    write_file(GA_DIR "/PPSA00002.txt", "activation=2\ntrigger_right=1\n");

    printf("the defaults are plain gyro aiming\n");

    /* What the page's reset button hands back. Someone who has lost their
     * tuning wants to land somewhere that works, not somewhere neutral, so
     * these are pinned: left trigger to switch it on, turning and tilting on
     * the right stick, read as a speed. */
    {
        ga_config_t d;

        ga_config_defaults(&d);
        check("it is on", d.enabled == 1, d.enabled, 1);
        check("the left trigger switches it on",
              d.activation == GA_ACT_TRIGGER && d.trigger_right == 0,
              d.activation, GA_ACT_TRIGGER);
        check("and a button condition would use L2 too",
              d.activation_mask == GA_BTN_L2, d.activation_mask, GA_BTN_L2);
        check("turning moves the right stick sideways",
              d.route[GA_SRC_YAW][GA_OUT_RIGHT_X] == -1,
              d.route[GA_SRC_YAW][GA_OUT_RIGHT_X], -1);
        check("tilting moves it vertically",
              d.route[GA_SRC_PITCH][GA_OUT_RIGHT_Y] == 1,
              d.route[GA_SRC_PITCH][GA_OUT_RIGHT_Y], 1);
        check("leaning does nothing until asked",
              d.route[GA_SRC_ROLL][GA_OUT_RIGHT_X] == 0 &&
              d.route[GA_SRC_ROLL][GA_OUT_RIGHT_Y] == 0,
              d.route[GA_SRC_ROLL][GA_OUT_RIGHT_X], 0);

        int left = 0;
        for (int s = 0; s < GA_SRC_COUNT; s++)
            if (d.route[s][GA_OUT_LEFT_X] != 0 ||
                d.route[s][GA_OUT_LEFT_Y] != 0)
                left++;
        check("nothing touches the left stick", left == 0, left, 0);

        int flow = 0;
        for (int s = 0; s < GA_SRC_COUNT; s++)
            if (d.read_mode[s] == GA_READ_FLOW)
                flow++;
        check("every rotation is read as a speed, which aiming wants",
              flow == GA_SRC_COUNT, flow, GA_SRC_COUNT);
    }

    printf("a game's own profile takes effect\n");
    int own = ga_config_for_title(&c, "PPSA00001", path, sizeof(path));
    check("the game's own profile is reported as in force", own == 1, own, 1);
    check("and is the file changes are kept in",
          !strcmp(path, GA_DIR "/PPSA00001.txt"), 1, 1);
    check("a value it names comes from it", fabsf(c.max_turn - 90.0f) < 0.01f,
          c.max_turn, 90.0);

    printf("switching games leaves nothing of the last one behind\n");

    /* Straight from the game above into the sparse one. Its profile names the
     * condition only, so everything else must come from the general settings,
     * never from the game just left. This is the reported fault exactly. */
    own = ga_config_for_title(&c, "PPSA00002", path, sizeof(path));
    check("the sparse profile is still in force", own == 1, own, 1);
    check("what it names comes from it",
          c.activation == GA_ACT_TRIGGER && c.trigger_right == 1,
          c.activation, GA_ACT_TRIGGER);
    check("what it leaves out falls back to the general settings",
          fabsf(c.max_turn - 300.0f) < 0.01f, c.max_turn, 300.0);
    check("and not to the game just left",
          fabsf(c.strength[GA_SRC_YAW] - 2.0f) < 0.01f,
          c.strength[GA_SRC_YAW], 2.0);
    check("including how a rotation is read",
          c.read_mode[GA_SRC_YAW] == GA_READ_FLOW,
          c.read_mode[GA_SRC_YAW], GA_READ_FLOW);
    check("and where it is routed", c.route[GA_SRC_YAW][GA_OUT_LEFT_X] == 0,
          c.route[GA_SRC_YAW][GA_OUT_LEFT_X], 0);

    printf("a game with no profile gets the general settings\n");

    /* The other half of the fault: with nothing saved for this game, the
     * previous game's settings stayed live and the next change wrote them
     * over the general ones. */
    ga_config_for_title(&c, "PPSA00001", path, sizeof(path));
    own = ga_config_for_title(&c, "PPSA09999", path, sizeof(path));
    check("no profile of its own is reported", own == 0, own, 0);
    check("changes are kept in the general settings",
          !strcmp(path, GA_CONFIG_PATH), 1, 1);
    check("and the general settings are what is in force",
          fabsf(c.max_turn - 300.0f) < 0.01f, c.max_turn, 300.0);
    check("not the settings of the game just left",
          fabsf(c.full_angle[GA_SRC_YAW] - 20.0f) < 0.01f,
          c.full_angle[GA_SRC_YAW], 20.0);

    printf("a key in no file at all falls back to its default\n");
    {
        ga_config_t d;

        ga_config_defaults(&d);
        /* hold_correct is in neither file above, as it would not be in any
         * file written before it existed. */
        ga_config_for_title(&c, "PPSA00002", path, sizeof(path));
        check("the default is used", fabsf(c.hold_correct - d.hold_correct)
              < 0.001f, c.hold_correct, d.hold_correct);
    }

    printf("a mode is kept as its difference from mode 0\n");
    {
        ga_config_t base, drive, back;
        char mpath[GA_PATH_MAX + 8];

        ga_config_mode_path(GA_DIR "/PPSA00003.txt", 1, mpath, sizeof(mpath));
        check("mode 1 sits beside the profile",
              strstr(mpath, "/PPSA00003.m1.txt") != NULL, 1, 1);
        ga_config_mode_path(GA_DIR "/PPSA00003.txt", 0, mpath, sizeof(mpath));
        check("mode 0 is the profile itself",
              strstr(mpath, "/PPSA00003.txt") != NULL, 1, 1);

        /* Mode 0 on foot, as a whole file. */
        ga_config_defaults(&base);
        base.modes = 2;
        base.max_turn = 240.0f;
        base.bias[1] = 0.002f;
        ga_config_save(&base, GA_DIR "/PPSA00003.txt");

        /* Mode 1 steers: always on, leaning held on the left stick. */
        drive = base;
        drive.activation = GA_ACT_ALWAYS;
        memset(drive.route, 0, sizeof(drive.route));
        drive.route[GA_SRC_ROLL][GA_OUT_LEFT_X] = -1;
        drive.read_mode[GA_SRC_ROLL] = GA_READ_HOLD;
        drive.full_angle[GA_SRC_ROLL] = 40.0f;
        /* Learned while driving: belongs to the pad, so not to this file. */
        drive.bias[1] = 0.004f;
        drive.modes = 3;
        drive.attach_wait = 30;
        ga_config_mode_path(GA_DIR "/PPSA00003.txt", 1, mpath, sizeof(mpath));
        ga_config_save_diff(&drive, &base, mpath);

        FILE *f = fopen(mpath, "r");
        char text[2048] = "";
        if (f) {
            size_t n = fread(text, 1, sizeof(text) - 1, f);
            text[n] = '\0';
            fclose(f);
        }
        check("only what differs is written",
              strstr(text, "max_turn") == NULL, 0, 0);
        check("what differs is", strstr(text, "route_roll_lx=-1") != NULL,
              1, 1);
        check("the drift offset is not a mode's to keep",
              strstr(text, "bias") == NULL, 0, 0);
        check("nor how many modes there are",
              strstr(text, "modes=") == NULL, 0, 0);
        check("nor how long the game is left to start",
              strstr(text, "attach_wait") == NULL, 0, 0);

        /* Read back the way the service does it. */
        ga_config_for_title(&back, "PPSA00003", path, sizeof(path));
        int had = ga_config_load_mode(&back, path, 1);
        check("the mode file is found", had == 1, had, 1);
        check("it steers with the left stick",
              back.route[GA_SRC_ROLL][GA_OUT_LEFT_X] == -1,
              back.route[GA_SRC_ROLL][GA_OUT_LEFT_X], -1);
        check("and no longer aims with the right",
              back.route[GA_SRC_YAW][GA_OUT_RIGHT_X] == 0,
              back.route[GA_SRC_YAW][GA_OUT_RIGHT_X], 0);
        check("it inherits mode 0's camera",
              fabsf(back.max_turn - 240.0f) < 0.01f, back.max_turn, 240.0);

        /* A change to mode 0 reaches the mode that did not mention it. */
        base.max_turn = 180.0f;
        ga_config_save(&base, GA_DIR "/PPSA00003.txt");
        ga_config_for_title(&back, "PPSA00003", path, sizeof(path));
        ga_config_load_mode(&back, path, 1);
        check("a later change on foot reaches the vehicle",
              fabsf(back.max_turn - 180.0f) < 0.01f, back.max_turn, 180.0);

        had = ga_config_load_mode(&back, path, 2);
        check("a mode with no file is just mode 0", had == 0, had, 0);
    }

    printf("the gestures lead where they should\n");
    check("a tap goes from on foot to the vehicle",
          ga_mode_after_gesture(0, 3, GA_GESTURE_TAP) == 1, 1, 1);
    check("and back", ga_mode_after_gesture(1, 3, GA_GESTURE_TAP) == 0, 0, 0);
    check("a tap leaves flying for on foot",
          ga_mode_after_gesture(2, 3, GA_GESTURE_TAP) == 0, 0, 0);
    check("a hold goes to flying",
          ga_mode_after_gesture(1, 3, GA_GESTURE_HOLD) == 2, 2, 2);
    check("and a hold leaves it",
          ga_mode_after_gesture(2, 3, GA_GESTURE_HOLD) == 0, 0, 0);
    check("with two modes a hold is a tap",
          ga_mode_after_gesture(0, 2, GA_GESTURE_HOLD) == 1, 1, 1);
    check("with one mode nothing moves",
          ga_mode_after_gesture(0, 1, GA_GESTURE_TAP) == 0, 0, 0);

    printf("the bundled GTA VI profile says what it means\n");
    {
        /* A misspelt key is silently ignored by the loader, which would leave
         * a mode quietly inheriting the setting it was meant to change. So
         * every key in every bundled file must be one the service knows. */
        static const char *const files[] = {
            "../profiles/gta6/gta6.txt",
            "../profiles/gta6/gta6.m1.txt",
            "../profiles/gta6/gta6.m2.txt",
        };
        int unknown = 0, read_any = 0;
        for (unsigned i = 0; i < sizeof(files) / sizeof(files[0]); i++) {
            FILE *f = fopen(files[i], "r");
            char line[128];
            ga_config_t scratch;

            ga_config_defaults(&scratch);
            if (!f) {
                printf("  cannot read %s\n", files[i]);
                unknown++;
                continue;
            }
            while (fgets(line, sizeof(line), f)) {
                char *eq = strchr(line, '=');
                if (line[0] == '#' || !eq)
                    continue;
                *eq = '\0';
                read_any++;
                if (ga_config_set(&scratch, line, eq + 1) != 0) {
                    printf("  %s: unknown key %s\n", files[i], line);
                    unknown++;
                }
            }
            fclose(f);
        }
        check("every key is one the service knows", unknown == 0 && read_any,
              unknown, 0);

        ga_config_t foot, drive, fly;
        ga_config_defaults(&foot);
        ga_config_load(&foot, files[0]);
        drive = foot;
        ga_config_load(&drive, files[1]);
        fly = foot;
        ga_config_load(&fly, files[2]);

        check("on foot aims while L2 is held",
              foot.activation == GA_ACT_TRIGGER && !foot.trigger_right,
              foot.activation, GA_ACT_TRIGGER);
        check("on the right stick",
              foot.route[GA_SRC_YAW][GA_OUT_RIGHT_X] == -1 &&
              foot.route[GA_SRC_PITCH][GA_OUT_RIGHT_Y] == 1, 1, 1);
        check("with three modes", foot.modes == 3, foot.modes, 3);
        check("left alone for its first 30 s", foot.attach_wait == 30,
              foot.attach_wait, 30);
        check("looking around at half strength outside aiming",
              fabsf(foot.look_scale - 0.5f) < 0.01f, foot.look_scale, 0.5);
        check("and steadier while R2 fires", foot.fire_filter == GA_FIRE_R2,
              foot.fire_filter, GA_FIRE_R2);
        check("in a vehicle it is always on, so L2 only brakes",
              drive.activation == GA_ACT_ALWAYS, drive.activation,
              GA_ACT_ALWAYS);
        check("and leaves the camera alone",
              drive.route[GA_SRC_YAW][GA_OUT_RIGHT_X] == 0 &&
              drive.route[GA_SRC_PITCH][GA_OUT_RIGHT_Y] == 0, 0, 0);
        check("leaning is held on the left stick",
              drive.route[GA_SRC_ROLL][GA_OUT_LEFT_X] != 0 &&
              drive.read_mode[GA_SRC_ROLL] == GA_READ_HOLD, 1, 1);
        check("but not tilting, which would wheelie a bike",
              drive.route[GA_SRC_PITCH][GA_OUT_LEFT_Y] == 0, 0, 0);
        check("flying banks and pitches on the left stick",
              fly.route[GA_SRC_ROLL][GA_OUT_LEFT_X] != 0 &&
              fly.route[GA_SRC_PITCH][GA_OUT_LEFT_Y] != 0 &&
              fly.read_mode[GA_SRC_PITCH] == GA_READ_HOLD, 1, 1);
        check("the vehicle keeps the on-foot camera numbers",
              fabsf(drive.max_turn - foot.max_turn) < 0.01f, drive.max_turn,
              foot.max_turn);
    }

    printf("measurements turn into settings\n");
    {
        uint64_t marks[GA_MEASURE_MARKS] = { 1000000, 2200000, 3400000 };
        float r = ga_measure_turn_rate(marks, 3);
        check("two laps of 1.2 s is 300 deg/s", fabsf(r - 300.0f) < 0.5f, r,
              300.0);
        check("one lap is not enough to trust",
              ga_measure_turn_rate(marks, 2) == 0.0f, 0, 0);
        check("a ramp that never saw movement says nothing",
              ga_measure_deadzone(0) == 0.0f, 0, 0);

        /* A game with a deadzone of 0.1 and a square curve turns at a
         * quarter of full speed halfway along its live travel. */
        float p = ga_measure_power(300.0f, 75.0f, 0.55f, 0.1f, 0.0f);
        check("a square curve is measured as 2", fabsf(p - 2.0f) < 0.01f, p,
              2.0);
        p = ga_measure_power(300.0f, 150.0f, 0.55f, 0.1f, 0.0f);
        check("a straight one as 1", fabsf(p - 1.0f) < 0.01f, p, 1.0);
        check("a part-way push inside the deadzone says nothing",
              ga_measure_power(300.0f, 10.0f, 0.55f, 0.6f, 0.0f) == 0.0f, 0,
              0);
    }

    printf(failures ? "\nconfig checks FAILED\n"
                    : "\nall config checks passed\n");
    return failures ? 1 : 0;
}
