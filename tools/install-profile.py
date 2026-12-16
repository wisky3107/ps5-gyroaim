#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Copies a bundled game profile onto the console over FTP.

    tools/install-profile.py <console ip> gta6
    tools/install-profile.py <console ip> gta6 --title PPSA38500
    tools/install-profile.py <console ip> gta6 --dry-run

A profile directory holds <name>.txt for the first mode and <name>.m<k>.txt
for the others. The service keys profiles by title id, so each file is written
as /data/gyroaim/<TITLE>.txt, <TITLE>.m1.txt and so on, once per title id: a
game sold in several regions has several ids, and only the one on the console
is ever read.

The service reads a profile when the game starts. With the game already
running, press "Reload from disk" in the portal instead.

Needs an FTP server on the console (ftpsrv, port 2121 by default) and nothing
outside Python's standard library.
"""
import argparse
import ftplib
import io
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
PROFILES = ROOT / "profiles"
REMOTE_DIR = "/data/gyroaim"

# Title ids each bundled profile is installed under when none is given.
# GTA VI: PPSA01547 and PPSA29660 are the ids reported in PlayStation's
# database; PPSA38500 is the id the author's copy carries.
KNOWN_TITLES = {
    "gta6": ["PPSA01547", "PPSA29660", "PPSA38500"],
}


def profile_files(name):
    folder = PROFILES / name
    if not folder.is_dir():
        sys.exit(f"no profile called {name!r} in {PROFILES}")
    files = {}
    for path in sorted(folder.glob(f"{name}*.txt")):
        suffix = path.name[len(name):]          # ".txt" or ".m1.txt"
        if suffix == ".txt" or (suffix.startswith(".m") and
                                suffix[2:-4].isdigit()):
            files[suffix] = path.read_bytes()
    if ".txt" not in files:
        sys.exit(f"{folder} has no {name}.txt for the first mode")
    return files


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("host", help="the console's address")
    ap.add_argument("profile", help="a folder under profiles/, e.g. gta6")
    ap.add_argument("--title", action="append",
                    help="title id to install under (repeatable)")
    ap.add_argument("--port", type=int, default=2121)
    ap.add_argument("--dry-run", action="store_true",
                    help="say what would be written and write nothing")
    args = ap.parse_args()

    titles = args.title or KNOWN_TITLES.get(args.profile)
    if not titles:
        sys.exit("give at least one --title for this profile")
    for t in titles:
        if not (len(t) == 9 and t[:4].isalpha() and t[:4].isupper()
                and t[4:].isdigit()):
            sys.exit(f"{t!r} is not a title id like PPSA12345")

    files = profile_files(args.profile)
    plan = [(f"{REMOTE_DIR}/{t}{suffix}", body)
            for t in titles for suffix, body in files.items()]

    if args.dry_run:
        for remote, body in plan:
            print(f"would write {remote} ({len(body)} bytes)")
        return

    ftp = ftplib.FTP()
    ftp.connect(args.host, args.port, timeout=10)
    ftp.login()
    try:
        ftp.mkd(REMOTE_DIR)
    except ftplib.error_perm:
        pass                                   # already there
    for remote, body in plan:
        ftp.storbinary(f"STOR {remote}", io.BytesIO(body))
        print(f"wrote {remote}")
    ftp.quit()
    print("done. Start the game, or press 'Reload from disk' in the portal "
          "if it is already running.")


if __name__ == "__main__":
    main()
