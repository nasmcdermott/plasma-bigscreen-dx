# Waydroid Leanback → Bigscreen bridge (finalized research)

**Status: finalized (2026-11-30).** Decision, design and install path below.

Can apps inside Waydroid that publish **Android TV Leanback "Watch Next" cards**
surface as cards in the Bigscreen Watch-Next rows? Short answer: **yes**, with a
privileged in-container bridge (route A, generic); a Nuvio-only variant needs no
privileges at all (route B, trivial). Routes exist for every privilege level;
host-root-per-poll (route C) is the fallback of last resort.

## 1. What is on this machine (grounded, 2026-11-30)

- Waydroid image: **Android 16 (SDK 36), TV form factor** — fingerprint
  `google/sabrina_prod_stable/sabrina:12/STTE.240615.007` (Google TV image),
  vendor string "WayDroid x86_64 Device (TV form factor)".
- The **full Leanback stack is present**: `com.android.providers.tv` (TvProvider
  with `watch_next_programs` support in system.img), `com.google.android.tvlauncher`,
  `com.google.android.tvrecommendations`, leanback overlays, plus the
  open-source `org.lineageos.tv.launcher`. A `com.nuvio.livetv` package is installed.
- Container data lives host-side under `~/.local/share/waydroid/data/data/…`,
  but `com.android.providers.tv/databases/tv.db` is **0700, uid 10013** →
  unreadable by the host user.
- `waydroid shell` requires **host root**; `adb root` is blocked upstream
  (waydroid issue #1015: adb root once granted host-root — fixed by blocking it).
- ADB (port 5555 via `192.168.240.112`) works while the session runs, but on
  this Android 16 image the `cmd`/`content` binder path from adbd is broken
  (servicemanager reports no services to shell processes; `content query` NPEs),
  so an adb-driven host bridge is **not reliable** here.
- Container→host networking is NAT: the host is the container's gateway
  (e.g. `192.168.240.1`). Any port we open on the host is reachable from
  container apps with **zero privileges and zero container-side ACL friction**.

## 2. Android's own access rule (the crux)

TvProvider rows are package-locked: third-party apps read/write **only their own**
channels/programs (source.android.com TV Input Framework docs; TvProvider source).
Full-database access is reserved for signatureOrSystem TV inputs and the TV app
(priv-app). So a plain bridge APK cannot read *other apps'* Watch Next cards.

## 3. Decision

**Adopt route A (privileged bridge APK inside the container) as the generic
solution, and route B (apps publish directly over HTTP) as the Nuvio fast path.**

- Route B needs **zero consumer work** (Bigscreen HTTP transport already exists)
  and zero container privileges — it is the path to activate first.
- Route A needs a **one-time sudo** to install a system overlay + privileged
  bridge APK; after that it is fully automatic and generic (any TV app with
  Leanback rows shows up in Bigscreen).
- Route C (host-root DB bridge) is kept only as a contingency if the overlay
  install proves unmaintainable on Waydroid upgrades.

## 4. Route A — privileged bridge APK (generic design)

### 4.1 Architecture

```
┌────────────────────────────────────────────┐
│ Waydroid container (Android 16 TV)         │
│                                            │
│  TV app A ──┐  writes watch_next rows      │
│  TV app B ──┤  (package-locked, each)      │
│  TV app C ──┘                              │
│                                            │
│  Bridge APK (priv-app, system overlay)     │
│   • READ_EXTERNAL..TV (signature-level)    │
│   • ContentResolver query loop             │
│   • TvProvider rows → watch-next spec v1   │
│   • POST /feed to host HTTP endpoint       │
│   • second endpoint: launch relay          │
└──────────────┬─────────────────────────────┘
               │ NAT (container → host gateway)
               ▼
┌────────────────────────────────────────────┐
│ Host (Plasma Bigscreen DX)                 │
│  • watch-next HTTP transport (exists)      │
│    slugs this feed as provider "waydroid"  │
│  • waydroid:// scheme helper (new,         │
│    mirrors the nuvio:// forwarding wrapper) │
└────────────────────────────────────────────┘
```

### 4.2 Bridge APK spec

- Package: `org.bigscreendx.leanbackbridge` (min SDK 33, target SDK 36).
- Installed as **priv-app via overlay**: `/var/lib/waydroid/overlay/system/priv-app/BigscreenBridge/`
  (APK + `privapp-permissions-bigscreen.xml` granting
  `com.android.providers.tv.permission.READ_WATCHLIST` /
  `READ_EPG_DATA`-class TV provider permissions at signature level — the overlay
  makes the container treat it as platform-signed for permission purposes).
- Foreground service (dataSync type) with a 60 s query loop:
  1. `query(watch_next_programs)` — all rows, all packages.
  2. Join `channels` for package/display-name metadata.
  3. Map to spec v1 (table below) → single JSON document.
  4. `POST http://<host-gateway>:<port>/watch-next/<provider-slug>` (chunked,
     last-write-wins, exactly like Nuvio's publish today).
- **Launch relay** (solves deep links, the part the host cannot do):
  `POST http://<host-gateway>:<port>/waydroid/launch` with body
  `{"intentUri": "<intent:...#Intent;...>"}` → the bridge
  `startActivity(Intent.parseUri(intentUri, 0))`. Exported components only;
  the bridge validates the target package exists before launching.
  Non-HTTP endpoint on the same socket: the consumer's
  `waydroid://play?...` links (spec §6 deep links) are translated host-side
  into relay POSTs by the scheme helper — mirroring `nuvio-forward`.
- Spec mapping (final):

| TvProvider column                    | spec v1 field                    |
|--------------------------------------|----------------------------------|
| `COLUMN_TITLE`                       | `title`                          |
| `COLUMN_SHORT_DESCRIPTION`           | `subtitle` fallback (genre/year preferred) |
| `COLUMN_POSTER_ART_URI`              | `poster`                         |
| `COLUMN_THUMBNAIL_ART_URI`           | `thumb`                          |
| `COLUMN_PREVIEW_VIDEO_URI`           | ignored                          |
| `COLUMN_INTENT_URI`                  | `link` (`nuvio://`-style deep link via relay) |
| `COLUMN_WATCH_NEXT_TYPE`             | `kind` (NEXT→`next`, CONTINUATION→`continue`, NEW→`next`) |
| `COLUMN_POSITION_MILLIS`             | `positionMs`                     |
| `COLUMN_DURATION_MILLIS`             | `durationMs`                     |
| `COLUMN_LAST_PLAYBACK_POSITION_MILLIS` | (same as position, dedup'd)    |
| `COLUMN_LAST_WATCH_ENGAGEMENT_TIME_UTC_MILLIS` | `lastEngagementAtMs`   |
| `COLUMN_INTERNAL_PROVIDER_ID`        | `ids.internal`                   |
| `COLUMN_EXTERNAL_IDS`                | `ids.*` (portable ids feed dedup)|
| `COLUMN_PACKAGE_NAME`                | provider slug suffix + card-id prefix |
| `COLUMN_CHANNEL_ID` → channels row   | `providerName` (display name)    |
| genre facets (`COLUMN_GENRE_*`)      | `subtitle` genre half            |

- Unknown producer/consumer fields stay **non-fatal** on both ends (spec §4).
- One feed per container, provider slug `waydroid`; per-app dedup keys are
  prefixed `waydroid:<package>:<id>` so two TV apps can't collide (§5).

### 4.3 Consumer-side work items (all small, additive)

1. HTTP transport: nothing (slug `waydroid` already generic).
2. New scheme helper `~/.local/bin/waydroid-forward` + desktop registration,
   copied from the `nuvio-forward` wrapper:
   `waydroid://…` → resolve intent → POST to bridge relay on host loopback.
3. Optional nicety: row subtitle shows the source display name from the
   channels table only when genre/year enrichment is absent.

### 4.4 Install path (one-time sudo, then unattended)

- Overlay write: `/var/lib/waydroid/overlay/system/…` is root-owned on this box.
- One-time sudo step (wizard, per the `wizard` skill):
  `sudo cp -a priv-app-bigscreen-bridge /var/lib/waydroid/overlay/system/`
  followed by `waydroid session stop && waydroid session start` to pick it up.
- After that the bridge needs no maintenance; upgrades re-copy the overlay.

## 5. Route B — apps publish directly (Nuvio, zero privileges)

An app inside Waydroid can POST its own spec-v1 document to the host HTTP
endpoint over NAT — no TvProvider, no bridge, no root. This is the same
transport Nuvio-desktop uses today, so the consumer needs **no changes**.
Flagged to the producer already as a roadmap item for Android Nuvio
(`POST /watch-next/<slug>` from the Android build's playback service).

Fastest to activate; covers Nuvio only, not other TV apps.

## 6. Route C — host-root DB bridge (contingency)

A root cron/systemd timer: `waydroid shell` + `sqlite3` on the container's
`tv.db` → map rows → drop `~/.local/state/watch-next/waydroid.json`. Fully
generic but needs host root on every poll (or a narrow pkexec/sudo rule).
Only if route A's overlay proves unmaintainable.

## 7. Resolved questions

1. *Does this image's TV launcher populate rows without GMS bless?* —
   Irrelevant to the decision: the bridge reads **TvProvider rows written by
   apps**, not the launcher's recommendation service. `tvrecommendations`
   crash-looping only means the container's own launcher may look empty; the
   rows apps write still exist in `watch_next_programs` and the bridge reads
   them directly.
2. *Overlay write access* — one-time sudo confirmed needed (root-owned
   `/var/lib/waydroid`); there is **no** user-grantable path to TvProvider
   full read (signature-level permission, `pm grant` refuses), which is what
   forces the priv-app overlay.
3. *`waydroid intent` CLI* — 1.0.x has no per-intent CLI; the launch relay in
   the bridge APK (§4.2) supersedes it.

## 8. Sequencing

1. **Now**: route B for Nuvio-Android (producer roadmap; consumer ready).
2. **Next**: build the bridge APK + overlay package (consumer-side helper
   `waydroid-forward` in parallel), with the one-time sudo install wizard.
3. **Verify end-to-end**: install a TV app in the container, confirm its
   Watch Next rows appear in Bigscreen within a 60 s cycle, and that
   `waydroid://` links launch the right intent through the relay.
4. Keep route C documented as contingency.

## Hard requirement learned from the desktop producer (2026-12-01)

A producer that publishes on a UI render instead of its source of truth will
stale-lag exactly like the desktop publisher did (progress committed in the
player / quit-from-player / deepLink playback never reached the feed; the
row was only correct after manual nudges). Android makes this worse: apps are
killed without a clean exit, so "save on close" cannot be relied on.

Therefore, for any Waydroid-side producer:

- **Publish from the source of truth on state change** (progress commit),
  never from a screen render. Mandatory, not a nicety.
- The out-of-band watcher pattern (our `watchnext-stamp-bridge` systemd
  timer reading a store and stamping the drop directory) is the proven
  fallback if an Android producer cannot comply — plan the relay to allow
  the consumer (or a helper) to read the app's progress store.
- Consumers tolerate it; the row simply follows whatever lands in the feed.
