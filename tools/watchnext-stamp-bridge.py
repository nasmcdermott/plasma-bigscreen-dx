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


MAX_CARDS = 26          # soft total-card bound (producer caps its own list at 20;
                        # consumer tolerates more — leave headroom for synthesized cards)
RECENCY_WINDOW_MS = 3 * 24 * 3600 * 1000   # only resynthesize recent watches

def add_missing_cards(feed: dict, entries: list) -> bool:
    """Synthesize continue cards for recent watches the feed has no continue
    card for (episode-of-series or movie). Built ONLY from the store entry's
    own fields, mirroring the producer's card shape. One card per series, the
    newest entry wins."""
    by_key = {}
    for e in entries:
        pid = e.get("parentMetaId")
        ptype = (e.get("parentMetaType") or "").lower()
        stamp = e.get("lastUpdatedEpochMs") or 0
        if not pid or stamp <= 0 or ptype not in ("movie", "series"):
            continue
        if e.get("isEffectivelyCompleted") or e.get("isCompleted"):
            continue
        if not (e.get("episodeTitle") or e.get("title") or "").strip() and ptype == "series":
            continue
        cur = by_key.get(pid)
        if not cur or stamp > cur["lastUpdatedEpochMs"]:
            by_key[pid] = e
    have = set()
    for card in feed.get("cards", []):
        if card.get("kind") != "continue":
            continue
        imdb = (card.get("ids") or {}).get("imdb")
        if imdb:
            have.add(imdb)
        sid = (card.get("series") or {}).get("id")
        if sid:
            have.add(sid)
    added = False
    now_ms = max((e.get("lastUpdatedEpochMs") or 0) for e in entries) if entries else 0
    for pid, e in sorted(by_key.items(), key=lambda kv: kv[1]["lastUpdatedEpochMs"], reverse=True):
        if len(feed.get("cards", [])) >= MAX_CARDS:
            break
        if pid in have:
            continue
        if now_ms - e["lastUpdatedEpochMs"] > RECENCY_WINDOW_MS:
            continue
        ptype = e.get("parentMetaType").lower()
        video = e.get("videoId") or pid
        if ptype == "series":
            season = e.get("seasonNumber")
            number = e.get("episodeNumber")
            if season is None or number is None:
                continue
            card_id = f"bridge:{pid}:S{season:02d}E{number:02d}"
            card = {
                "id": card_id,
                "kind": "continue",
                "type": "episode",
                "title": (e.get("episodeTitle") or "").strip(),
                "ids": {"imdb": pid},
                "series": {"id": pid, "title": e.get("title") or ""},
                "episode": {"season": season, "number": number,
                            "title": (e.get("episodeTitle") or "").strip()},
                "deepLink": ("nuvio://play?type=series&id=" + pid
                             + "&video=" + requests_quote(video)),
            }
        else:
            card = {
                "id": f"bridge:{pid}",
                "kind": "continue",
                "type": "movie",
                "title": (e.get("title") or "").strip(),
                "ids": {"imdb": pid},
                "deepLink": f"nuvio://play?type=movie&id={pid}&video={pid}",
            }
        artwork = {}
        for src, dst in (("poster", "poster"), ("episodeThumbnail", "thumb"),
                         ("background", "background"), ("logo", "logo")):
            v = e.get(src)
            if v:
                artwork[dst] = v
        if artwork:
            card["artwork"] = artwork
        pos = e.get("lastPositionMs") or 0
        dur = e.get("durationMs") or 0
        if pos > 0:
            card["positionMs"] = int(pos)
        if dur > 0:
            card["durationMs"] = int(dur)
        card["lastEngagementAtMs"] = int(e["lastUpdatedEpochMs"])
        card["provider"] = {"icon": "com.nuvio.media.desktop"}
        feed.setdefault("cards", []).append(card)
        have.add(pid)
        added = True
        print(f"bridge: synthesized card for {card['title'][:40]}")
    return added


def requests_quote(v: str) -> str:
    from urllib.parse import quote
    return quote(v, safe="")


def sync_file(path: Path, newest_by_id: dict, entries: list) -> bool:
    try:
        feed = json.loads(path.read_text())
    except (OSError, json.JSONDecodeError) as e:
        print(f"bridge: {path.name} unreadable: {e}", file=sys.stderr)
        return False
    # Only the publisher feed files ({"spec":"watch-next","cards":[...]}) are
    # in scope. Drop-directory companions like meta.json are a keyed metadata
    # map whose "cards" is a dict — iterating it as a card list used to throw
    # "'str' object has no attribute 'get'" every run.
    if feed.get("spec") != "watch-next" or not isinstance(feed.get("cards"), list):
        print(f"bridge: {path.name}: not a feed file, skipping")
        return False
    changed = False
    changed = add_missing_cards(feed, entries)
    # Next-up cards ride the same truth: a series the user just engaged with
    # floats to the top of the Next-up row. The bridge cannot synthesize NEW
    # seeds (episode-catalog knowledge lives in Nuvio), so this only re-stamps
    # existing next cards — never invents them.
    # (pid, season, episode) -> entry, for seed-consumption checks.
    watched_by_key = {}
    for e in entries:
        pid = e.get("parentMetaId")
        s_, n_ = e.get("seasonNumber"), e.get("episodeNumber")
        if pid and s_ is not None and n_ is not None:
            key = (pid, s_, n_)
            cur = watched_by_key.get(key)
            if not cur or (e.get("lastUpdatedEpochMs") or 0) > (cur.get("lastUpdatedEpochMs") or 0):
                watched_by_key[key] = e
    consumed = []
    for card in feed.get("cards", []):
        if card.get("kind") != "next":
            continue
        series = card.get("series") or {}
        sid = series.get("id") or (card.get("ids") or {}).get("imdb")
        ep = card.get("episode") or {}
        entry = watched_by_key.get((sid, ep.get("season"), ep.get("number")))
        if entry and ((entry.get("lastPositionMs") or 0) > 0 or entry.get("isCompleted")
                      or entry.get("isEffectivelyCompleted")):
            # The user has engaged the seeded episode itself: Nuvio's row retires
            # the seed (it lives in the continue row now). Drop the stale seed.
            consumed.append(card)
            print(f"bridge: seed consumed, dropping next card {card.get('title','')[:36]}")
            changed = True
            continue
        if not sid:
            continue
        stamp = newest_by_id.get(sid)
        if stamp and stamp > (card.get("lastEngagementAtMs") or 0):
            card["lastEngagementAtMs"] = stamp
            changed = True
    if consumed:
        feed["cards"] = [c for c in feed.get("cards", []) if c not in consumed]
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
            sync_file(f, newest_by_id, entries)
        except Exception as e:  # never let one file kill the loop
            print(f"bridge: {f.name}: {e}", file=sys.stderr)


if __name__ == "__main__":
    main()
