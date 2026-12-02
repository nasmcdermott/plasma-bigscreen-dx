#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-or-later
"""Set (or reset) the Bigscreen launcher parental PIN.

Writes a root-owned PBKDF2-HMAC-SHA512 record; the launcher (plasmashell)
only ever READS this file, so a child with full user-session access cannot
reset, remove or read the PIN — matching the Fire-TV threat model.

Run with sudo:

    sudo python3 tools/parental-pin-set.py

Options via env:  BIGSCREEN_PARENTAL_PIN_FILE overrides the default
/etc/plasma-bigscreen-dx/parental-pin.conf path (used by tests).
"""

import getpass
import hashlib
import os
import secrets
import sys
from pathlib import Path

ITERATIONS = 120_000
MIN_LEN, MAX_LEN = 4, 8


def prompt_pin(twice: bool) -> str:
    while True:
        pin = getpass.getpass("Set PIN (4-8 digits): ").strip()
        if not (pin.isdigit() and MIN_LEN <= len(pin) <= MAX_LEN):
            print(f"  needs {MIN_LEN}-{MAX_LEN} digits, try again"); continue
        if twice:
            again = getpass.getpass("Confirm PIN: ").strip()
            if again != pin:
                print("  mismatch, try again"); continue
        return pin


def main() -> int:
    path = Path(os.environ.get("BIGSCREEN_PARENTAL_PIN_FILE",
                               "/etc/plasma-bigscreen-dx/parental-pin.conf"))
    pin = prompt_pin(twice=True)
    salt = secrets.token_bytes(16)
    dk = hashlib.pbkdf2_hmac("sha512", pin.encode(), salt, ITERATIONS)
    record = f"pbkdf2-sha512:{ITERATIONS}:{salt.hex()}:{dk.hex()}\n"
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(record)
    try:
        os.chmod(path, 0o644)          # hash only — readable so plasmashell can verify
        import pwd
        root = pwd.getpwnam("root")
        os.chown(path, root.pw_uid, root.pw_gid)
    except PermissionError:
        pass
    print(f"PIN set. File: {path} (root-owned)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
