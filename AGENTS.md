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
5. **Neighbour check**: list the features adjacent to what you touched and
   verify each still works (e.g. touching the hero → check rows, favorites,
   weather, settings pages still render and navigate). A feature the user
   used this session is a feature that must still work after the change.
6. **State honesty**: report anything the user must re-do after the change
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

## Machine-state gotchas

- `console.log` is swallowed in release plasmashell — use `console.warn`.
- Never bare `pkill -f` (it matches the invoking shell); use `pgrep` + `kill`.
- `XMLHttpRequest.DONE` — the Qt QML constant is `DONE`, not `Done`.
- Cache-version bumps (`_v` in `sgdbHeroMap`) force full SGDB re-resolution
  (~100 apps, several minutes of staggered requests). Bump only when the
  change warrants it; say so when you bump.
