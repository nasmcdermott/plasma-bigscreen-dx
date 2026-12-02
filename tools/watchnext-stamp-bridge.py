#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-or-later
"""Watch-Next stamp bridge (TEMPORARY until the producer publishes on progress commit).

Live finding 2026-12-01: Nuvio's feed publisher publishes the row aggregate the
Home screen re-saves; progress committed in the player (quit-from-player,
deepLink playback, crash) never reaches the feed until some later home render,
so the Bigscreen Watch-Next row lags behind what the user actually watched.

This bridge closes the lag conservatively, without reimplementing the row:

  - reads Nuvio's own progress store (nuvio_watch_progress.properties),
  - for each *continue* card already present in a drop-directory feed, finds
    the matching entry by portable id (series imdb for episodes, card imdb for
    movies),
  - if the store's stamp is NEWER than the card's, rewrites only that card's
    lastEngagementAtMs (atomic temp+rename, exactly like the producer does),

It never adds, removes or reorders cards, never touches other fields, and
writes nothing when everything is already in sync. The next real publisher
output simply overwrites it.

Exits 0 always; failures are logged to the journal via stderr.
"""

import json
import os
import re
import sys
import tempfile
from pathlib import Path

HOME = Path.home()
PROGRESS_STORE = HOME / ".config/nuviohtpc/accounts/a-a2a1bf68/nuvio_watch_progress.properties"
FEED_DIR = Path(os.environ.get("XDG_STATE_HOME", HOME / ".local/state")) / "watch-next"
PROFILE_KEY_RE = re.compile(r"watch_progress_1[ ]?=(.*)", re.S)


def unescape_java(raw: str) -> str:
    out, i = [], 0
    while i < len(raw):
        c = raw[i]
        if c == "\\" and i + 1 < len(raw):
            n = raw[i + 1]
            if n == "u" and i + 5 < len(raw):
                out.append(raw[i:i+6]); i += 6; continue
            out.append(n); i += 2; continue
        out.append(c); i += 1
    return "".join(out)


def load_progress():
    try:
        raw = PROGRESS_STORE.read_text()
    except OSError as e:
        print(f"bridge: progress store unreadable: {e}", file=sys.stderr)
        return {}
    m = PROFILE_KEY_RE.search(raw)
    if not m:
        return {}
    try:
        return json.loads(unescape_java(m.group(1).strip()))
    except json.JSONDecodeError as e:
        print(f"bridge: progress store parse failed: {e}", file=sys.stderr)
        return {}


def card_portable_ids(card):
    ids = set()
    imdb = (card.get("ids") or {}).get("imdb")
    if imdb:
        ids.add(imdb)
    series_id = (card.get("series") or {}).get("id")
    if series_id:
        ids.add(series_id)
    return ids


def sync_file(path: Path, newest_by_id: dict) -> bool:
    try:
        feed = json.loads(path.read_text())
    except (OSError, json.JSONDecodeError) as e:
        print(f"bridge: {path.name} unreadable: {e}", file=sys.stderr)
        return False
    changed = False
    for card in feed.get("cards", []):
        if card.get("kind") != "continue":
            continue
        stamp = max((newest_by_id[i] for i in card_portable_ids(card) if i in newest_by_id),
                    default=None)
        if stamp and stamp > (card.get("lastEngagementAtMs") or 0):
            card["lastEngagementAtMs"] = stamp
            changed = True
    if not changed:
        return False
    # Atomic replace, same-directory rename — consumers watch for exactly this.
    fd, tmp = tempfile.mkstemp(dir=path.parent, prefix=".bridge.", suffix=".tmp")
    try:
        with os.fdopen(fd, "w") as f:
            json.dump(feed, f)
        os.replace(tmp, path)
    except OSError:
        try:
            os.unlink(tmp)
        except OSError:
            pass
        raise
    print(f"bridge: refreshed stamps in {path.name}")
    return True


def main() -> None:
    entries = load_progress().get("entries") or []
    newest_by_id = {}
    for e in entries:
        pid = e.get("parentMetaId")
        stamp = e.get("lastUpdatedEpochMs") or 0
        if pid and stamp:
            if stamp > newest_by_id.get(pid, 0):
                newest_by_id[pid] = stamp
    try:
        files = sorted(FEED_DIR.glob("*.json"))
    except OSError:
        return
    for f in files:
        if f.name.startswith("."):
            continue
        try:
            sync_file(f, newest_by_id)
        except Exception as e:  # never let one file kill the loop
            print(f"bridge: {f.name}: {e}", file=sys.stderr)


if __name__ == "__main__":
    main()
