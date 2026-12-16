/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once

#include "pad.h"     /* button bits */
#include "stub.h"

#include <stdint.h>

/* Overridable so the settings layering can be exercised on a host, where
 * there is no /data. */
#ifndef GA_DIR
#define GA_DIR              "/data/gyroaim"
#endif
#define GA_CONFIG_PATH      GA_DIR "/settings.txt"
#define GA_PATH_MAX         96

/* Settings as a person thinks about them.
 *
 * Deliberately not the struct the stub reads. Here a sensitivity is a
 * magnitude with a separate inversion flag and a curve is an exponent; the
 * stub gets signed numbers and sampled tables, because it can neither negate
 * a float nor call powf.
 */
typedef struct {
    /* what it does */
    int   enabled;
    int   space;               /* GA_SPACE_* */

    /* when it applies */
    int   activation;          /* GA_ACT_* */
    int   trigger_right;       /* 0 L2, 1 R2 */
    int   trigger_threshold;   /* 1-255 */
    uint32_t activation_mask;  /* button bits for GA_ACT_BUTTON */

    /* Where each rotation goes: route[source][destination] is -1, 0 or +1.
     * A rotation may drive several controls and a control may be driven by
     * several rotations, which is what allows the two sticks to be split
     * between axes. */
    int   route[GA_SRC_COUNT][GA_OUT_COUNT];

    /* How much, per rotation, in camera degrees per degree of hand movement,
     * so 1.0 moves the view as far as the hands move. Used when the rotation
     * is read as a speed. */
    float strength[GA_SRC_COUNT];

    /* How each rotation is read, and when read as a held angle, how far from
     * rest pushes the control all the way. */
    int   read_mode[GA_SRC_COUNT];      /* GA_READ_* */
    float full_angle[GA_SRC_COUNT];     /* degrees */

    /* Fraction of a held angle shed per second. 0 holds indefinitely. */
    float recentre;

    /* How close to rest counts as at rest, as a fraction of the full angle. */
    float hold_band;
    float hold_correct;       /* per second, toward what gravity measures */

    /* Take the rest position afresh each time the condition engages. */
    int   rest_on_activate;

    /* Acceleration: multiply by 1 below lo_rate, rising to accel_mul at
     * hi_rate. A multiplier of 1 means none. */
    float accel_mul;
    float sens_lo_rate;        /* deg/s where the ramp starts */
    float sens_hi_rate;        /* deg/s where it is fully applied */

    int   axis_yaw;            /* which gyro axis is which rotation: 0 x, 1 y, 2 z */
    int   axis_pitch;
    int   axis_roll;

    /* the game's own camera, which everything else is measured against.
     * max_turn is how fast it spins at full stick; the three curve numbers
     * describe what it does to a stick value before using it. */
    float max_turn;            /* deg/s */
    float game_deadzone;       /* fraction of travel ignored at the centre */
    float game_outer;          /* fraction ignored at the edge */
    float game_power;          /* response curve exponent */

    /* steadiness */
    float tighten;             /* deg/s pulled toward zero */
    float smooth_rate;         /* deg/s below which motion is averaged */
    float carry_cap;           /* stick-seconds of held-back flick */

    /* the physical stick */
    int   merge_stick;
    int   stick_deadzone;      /* counts from centre before it counts as used */
    int   stick_pauses;        /* a stick in use drops the gyro on that stick */

    /* Modes: how many the two-finger gesture moves between (1 turns the idea
     * off), whether the gesture is watched for, and whether a change is
     * confirmed with a pulse. These belong to the game rather than to any one
     * mode, so they are always kept in the base settings. */
    int   modes;
    int   mode_gesture;
    int   mode_buzz;

    /* Seconds from a game's launch before it is touched at all. Some titles,
     * GTA VI backported to an older firmware among them, crash when their
     * memory is reached into while they are still starting, and the console
     * then needs a restart before they run again. Game-wide, as above. */
    int   attach_wait;

    /* Gyro outside the condition, at this fraction of the strength. 0 off. */
    float look_scale;
    int   look_pitch;          /* tilting takes part in it too */

    /* Steadier while firing: which trigger fires (GA_FIRE_*), how far it must
     * be pulled, how long the effect outlasts it, and the tightening and
     * smoothing thresholds in force meanwhile. */
    int   fire_filter;
    int   fire_threshold;
    int   fire_hold_ms;
    float fire_tighten;
    float fire_smooth;

    /* drift */
    int   calibrate;           /* learn the resting offset automatically */
    float bias[3];             /* rad/s, learned or set by hand */

    /* feel */
    int   rumble;
    float rumble_scale;
    int   rumble_period_ms;
} ga_config_t;

void ga_config_defaults(ga_config_t *c);
void ga_config_clamp(ga_config_t *c);

int ga_config_load(ga_config_t *c, const char *path);
int ga_config_save(const ga_config_t *c, const char *path);

/* GA_DIR/<title>.txt, so each game can keep its own numbers. */
void ga_config_title_path(const char *title, char *out, size_t n);

/* The settings in force for one game: defaults, then the general settings,
 * then that game's own profile, each layered over the last. Writes the path
 * later changes belong in. 1 if the game has a profile, 0 if not, -1 on bad
 * arguments. */
int ga_config_for_title(ga_config_t *c, const char *title,
                        char *path, size_t n);

/* Fills the settings half of the shared page, including the sampled curves. */
void ga_config_to_args(const ga_config_t *c, ga_args_t *a);

/* Fills the float constants the stub needs. Called once before injecting. */
void ga_args_init_consts(ga_args_t *a);

/* Applies one "key=value" setting. Returns 0 if the key was known. */
int ga_config_set(ga_config_t *c, const char *key, const char *value);

int ga_config_json(const ga_config_t *c, char *out, size_t n);

/* ---- modes -------------------------------------------------------------- *
 *
 * Mode 0 lives in the ordinary file, the general settings or a game's
 * profile. Mode k beside it, with ".m<k>" before the extension, holding only
 * what differs from mode 0. So a vehicle mode says "steer with the left
 * stick, always on" and inherits the drift offset, the camera numbers and
 * everything else, and a change to those on foot reaches every mode. */

/* The file mode `mode` is kept in, given the file mode 0 is kept in. */
void ga_config_mode_path(const char *base, int mode, char *out, size_t n);

/* Lays mode `mode`'s file over `c`, which should hold mode 0. Returns 1 if
 * that mode has a file, 0 if not. */
int ga_config_load_mode(ga_config_t *c, const char *base, int mode);

/* Writes only the keys where `c` differs from `base`, leaving out the ones
 * that belong to the game as a whole: the drift offset and the mode keys. */
int ga_config_save_diff(const ga_config_t *c, const ga_config_t *base,
                        const char *path);

/* Which mode a gesture leads to. A tap goes between on foot and the first
 * vehicle mode, and back to on foot from anywhere else; a hold goes to the
 * third mode and back. With fewer modes a hold acts as a tap. */
int ga_mode_after_gesture(int mode, int modes, int kind);

/* ---- measuring the game's camera ----------------------------------------- */

/* Turn rate in degrees a second from the landmark marks of a SPIN: one full
 * turn between each mark and the next. Uses the first mark and the last, so
 * reaction time cancels. 0 when there are too few marks to say. */
float ga_measure_turn_rate(const volatile uint64_t *marks, unsigned n);

/* The deadzone as a fraction of travel, from the count a RAMP stopped at.
 * One count is taken off for the press arriving a moment after the camera
 * moved. 0 when the ramp never saw the camera move. */
float ga_measure_deadzone(unsigned count);

/* The response curve's exponent from the turn rate at full deflection and at
 * a partial one, given the deadzones. 0 when it cannot be worked out. */
float ga_measure_power(float full_rate, float partial_rate, float deflection,
                       float deadzone, float outer);

/* Takes the service off the console: the copy pldmgr starts at boot, its line
 * in pldmgr's list, and optionally everything under GA_DIR. The running
 * process is not what this removes; the caller exits afterwards.
 *
 * Done here rather than in the control panel because this process runs
 * outside the sandbox, where a directory can actually be read. Returns the
 * number of files removed. */
int ga_uninstall(int remove_settings);

/* Looks at the stillness window the stub filled in and, if the pad really was
 * still, eases the resting offset toward what it measured. Returns 1 if the
 * bias changed. Always arranges for a fresh window. */
int ga_config_calibrate(ga_config_t *c, const ga_args_t *live,
                        uint32_t *epoch);
