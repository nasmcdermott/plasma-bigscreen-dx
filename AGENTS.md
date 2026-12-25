# AGENTS.md — working rules for this repo

This is the user's **daily-driver desktop** (Plasma Bigscreen is their real
session). Every change ships to a machine someone lives on. These rules are
binding for any agent working here.

## The regression rule

A change may **not regress any feature that already works** — fixing one thing
at the cost of another is a broken change, not a trade-off. Every task ends by
re-verifyng the touched area *and* its neighbours, not only the new feature.

## Self-check before declaring done

Run this checklist on every task; "done" means every line is checked, in
order:

1. **Build**: `cmake --build build -j8` completes with no errors.
2. **Lint**: `qmllint` on every touched `.qml` file reports no errors.
3. **Type check**: every `Bigscreen.*` / `Kirigami.*` type referenced in
   touched QML is verified to exist in the component set — one unknown type
   kills the whole homescreen applet (all rows, home, focus, settings die
   together). Grep the actual component set; never trust memory.
4. **Clean load**: restart the live shell, then confirm the journal shows
   **zero** `error when loading applet` / `is not a type` / `Cannot assign`
   / `multiple times` / unexpected `ReferenceError` lines. The pre-existing
   upstream `updateFavoriteStorageIds` error is the only acceptable noise.
5. **Walk the user path with real input** — no UI change is "done" until the
   complete user cycle has been driven with injected input (`wtype`/`ydotool`
   against the live shell, or a focused harness window), verified by
   screenshots or journal output, not by reading code:
   - open the surface → navigate it with arrows → commit the action,
   - **cancel and back out of it** (Back/Escape) from every state it can be
     entered from — a surface the user cannot leave is a bricked shell,
   - confirm focus lands somewhere navigable after it closes.
   If driving real input is genuinely impossible, say so explicitly and
   mark the feature "unverified — needs the user to test"; never claim a
   flow works because the code reads correctly.
6. **Neighbour check**: list the features adjacent to what you touched and
   verify each still works (e.g. touching the hero → check rows, favorites,
   weather, settings pages still render and navigate). A feature the user
   used this session is a feature that must still work after the change.
7. **State honesty**: report anything the user must re-do after the change
   (cache wipes, restarts, reboots) and anything you observed regress.

## Live-session rules (this machine runs Bigscreen as its real session)

- The working setup: systemd `plasma-plasmashell.service` stopped, plasmashell
  run with `QT_PLUGIN_PATH=$PWD/build/bin`. **A reboot loses the env var** and
  starts the stock plugin with our QML package — half the shell dies
  (missing rows, TypeErrors on our plugin-only methods). After any reboot,
  restore the swap before judging feature state:
  `systemctl --user stop plasma-plasmashell.service; kill <pid>; env
  QT_PLUGIN_PATH=$PWD/build/bin /usr/bin/plasmashell --no-respawn &`.
  The permanent fix is the systemd drop-in (see `docs/` or ask the user).
- Each shell restart kills the user's desktop live. **Batch restarts** — one
  restart per finished change, never per debug probe — and say so plainly
  when it happens.
- Restarting the shell also restarts their media playback context. Check
  whether Nuvio is playing before restarting; wait if so.

## UI design rules (keyboard / remote / gamepad first)

- One modal surface at a time. New panels **replace** the surface they were
  opened from (same overlay, swapped content) instead of stacking a second
  overlay on top; never hand focus across two live overlays.
- Every surface defines its exit path up front (Back/Escape → where?), and
  the exit target must be a navigable focus point — not a dead focus void.
- Text fields raise the OSK on focus and return it to Never on blur; arrows
  must move between fields and buttons without the mouse ever being needed.
- Use `Connections` (not use-site `onX` handlers) when adding signal
  handlers to a component that already defines one, or the component's
  internal handler is silently replaced.
- Hero logo scale is unified (user request 2026-12-01): every hero logo —
  SGDB app wordmark or media logo — sizes by the live-measured Nuvio rule
  (width budget = 25% of the hero column, height follows aspect, portrait
  capped), scaled 1.1x → width 27.5%, cap 11 gridUnits (`HomeHero.qml`).
  No fixed-height app branch. The hero band also renders the card's §3
  `summary` under the subtitle (3 lines, elided) when the feed carries it.

## Parental PIN pad conventions

- `PinPadOverlay` follows the Fire-TV input model: direction keys enter
  the digits shown on the active page (Menu flips 1-4 → 5-8 → 9-0), ✓
  submits, Back deletes (close when empty). No focus navigation anywhere
  in the pad — directions are digits. Number keys 0-9 still work when the
  device has them; the small row (page toggle/backspace/submit) is
  pointer-only.
- The pad owns Back via `BigscreenUI.BackHandler.enabled: false` and handles
  Escape in the tile Keys handler; do not re-enable the sidebar handler.
- The PIN hash (PBKDF2-HMAC-SHA512, 120k iterations) lives at
  `/etc/plasma-bigscreen-dx/parental-pin.conf` (root:root 644). Installing
  a PIN goes through pkexec → session polkit dialog (admin gate). The
  legacy user-owned `~/.config/plasma-bigscreen-dx/parental-pin.conf`
  still verifies while the system file is absent.
  `BIGSCREEN_PARENTAL_PIN_FILE` env override = direct un-elevated write
  (tests/harnesses only).
- Locking AND unlocking an app (`AppOptionsDrawer` toggleLock) both
  require the PIN; a change/new PIN additionally requires the polkit
  authorization.
- `kcms/security` (the settings app's Security page, commit fc7b6e3+)
  links `parentalcontrol.{h,cpp}` directly and embeds a pad variant in
  the settings design language (ButtonDelegate rows, key navigation).
  Keep pad behavior in sync between the launcher and the KCM. The KCM
  only loads via `QT_PLUGIN_PATH` (build/bin) — same env the settings
  app inherits from plasmashell.

## Machine-state gotchas

- `console.log` is swallowed in release plasmashell — use `console.warn`.
- Never bare `pkill -f` (it matches the invoking shell); use `pgrep` + `kill`.
- `XMLHttpRequest.DONE` — the Qt QML constant is `DONE`, not `Done`.
- Cache-version bumps (`_v` in `sgdbHeroMap`) force full SGDB re-resolution
  (~100 apps, several minutes of staggered requests). Bump only when the
  change warrants it; say so when you bump.
