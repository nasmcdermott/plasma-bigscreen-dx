#!/usr/bin/env bash
# dx doctor — verify the dx user-space stack is intact after a re-login/update,
# and optionally auto-repair the two regressions we've seen (daemon unit race,
# clobbered pointer-nav setting).
#
#   dx-doctor.sh           check only
#   dx-doctor.sh --fix     check + repair what is repairable
#
# SPDX-License-Identifier: GPL-2.0-or-later

set -u
FIX=0
[ "${1:-}" = "--fix" ] && FIX=1

export XDG_RUNTIME_DIR="${XDG_RUNTIME_DIR:-/run/user/$(id -u)}"
HOME="$HOME"
DXROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PASS=0; FAIL=0; REPAIRED=0

ok()   { echo "  ok    $1"; PASS=$((PASS+1)); }
bad()  { echo "  FAIL  $1"; FAIL=$((FAIL+1)); }
fix()  { echo "  FIXED $1"; REPAIRED=$((REPAIRed+1)); REPAIRED=$((REPAIRED+1)); }
warn() { echo "  note  $1"; }

section() { echo; echo "== $1"; }

# ---------------------------------------------------------------- keyboard --
section "plasma-keyboard (dx)"
KB_BIN="$HOME/.local/bin/plasma-keyboard-dx"
KB_DESK="$HOME/.local/share/applications/org.kde.plasma.keyboard.desktop"
KB_STYLE="$HOME/.local/share/plasma-keyboard-style/QtQuick/VirtualKeyboard/Styles/BreezeCentered"
KB_LAYOUT="$HOME/.local/share/plasma/keyboard/layouts/en_US"

if [ -x "$KB_BIN" ]; then ok "binary $KB_BIN"; else bad "binary missing"; fi
grep -q "^Exec=.*QML_IMPORT_PATH=$HOME/.local/share/plasma-keyboard-style:$HOME/.local/share/plasma-bigscreen-qml.*plasma-keyboard-dx" "$KB_DESK" 2>/dev/null \
    && ok "desktop override Exec -> dx binary + QML styles/settings" \
    || { bad "desktop override Exec wrong/missing";
         if [ $FIX = 1 ]; then
             [ -f "$KB_DESK" ] || cp /usr/share/applications/org.kde.plasma.keyboard.desktop "$KB_DESK"
             sed -i "s|^Exec=.*|Exec=env QML_IMPORT_PATH=$HOME/.local/share/plasma-keyboard-style:$HOME/.local/share/plasma-bigscreen-qml $KB_BIN|" "$KB_DESK"
             echo "  FIXED desktop override Exec"; REPAIRED=$((REPAIRED+1))
         fi; }
[ -f "$KB_STYLE/style.qml" ] && grep -q "BreezeCentered" "$KB_STYLE/qmldir" 2>/dev/null \
    && ok "BreezeCentered style installed" || bad "BreezeCentered style missing"
grep -q "horizontalCenter" "$KB_STYLE/style.qml" 2>/dev/null \
    && ok "centered candidate strip in style" || bad "style.qml not centered"
grep -q "keyContentScale" "$KB_STYLE/style.qml" 2>/dev/null \
    && ok "key hover/focus zoom + accent inversion in style" || bad "style.qml key states missing"
[ -f "$KB_LAYOUT/PredictiveInputMethod.qml" ] && [ -f "$KB_LAYOUT/corpus.js" ] \
    && ok "predictive layouts present" || bad "predictive layouts missing"

IM=$(kreadconfig6 --file kwinrc --group Wayland --key InputMethod 2>/dev/null)
if [ "$IM" = "$KB_DESK" ]; then ok "kwinrc InputMethod -> user desktop file";
else bad "kwinrc InputMethod = '$IM'";
     if [ $FIX = 1 ]; then
         kwriteconfig6 --notify --file kwinrc --group Wayland --key InputMethod "$KB_DESK"
         echo "  FIXED kwinrc InputMethod"; REPAIRED=$((REPAIRED+1))
     fi; fi

# ---------------------------------------------------------- inputhandler ---
section "inputhandler daemon (dx)"
IH_BIN="$HOME/.local/bin/plasma-bigscreen-inputhandler-dx"
IH_BIN="$HOME/.local/bin/plasma-bigscreen-inputhandler-dx"
IH_SHIM="$HOME/.local/bin/plasma-bigscreen-inputhandler"
IH_SRC="$DXROOT/inputhandler"
[ -x "$IH_BIN" ] && ok "binary $IH_BIN" || bad "binary missing"
[ -e "$IH_SHIM" ] && ok "PATH shim plasma-bigscreen-inputhandler" || bad "PATH shim missing"

# Drift detector: the installed daemon must match a build of the current repo
# tree, so a stale install can never masquerade as "healthy".
if [ -x "$IH_BIN" ] && [ -f "$DXROOT/build/bin/plasma-bigscreen-inputhandler" ]; then
    if cmp -s "$IH_BIN" "$DXROOT/build/bin/plasma-bigscreen-inputhandler"; then
        ok "installed daemon matches repo build"
    else
        bad "installed daemon differs from repo build (redeploy: install and restart)"
    fi
fi

# Gate invariant: GamepadPointerNavigation must survive in the rc (user toggle
# must persist); rc absent keys are fine, contradictory stale values are not.
GATE_RC=$(kreadconfig6 --file plasma-bigscreen-inputhandlerrc --group General --key GamepadPointerNavigation 2>/dev/null)
case "$GATE_RC" in
    true|"") ok "gamepad cursor gate in rc: '${GATE_RC:-<absent=false>}'";;
    *) bad "gamepad cursor gate in rc: '$GATE_RC' (unexpected value)";;
esac
[ -x "$IH_BIN" ] && ok "binary $IH_BIN" || bad "binary missing"
[ -e "$IH_SHIM" ] && ok "PATH shim plasma-bigscreen-inputhandler" || bad "PATH shim missing"

RUNNING=""
for p in $(pgrep -f "plasma-bigscreen-inputhandler" 2>/dev/null); do
    exe=$(readlink "/proc/$p/exe" 2>/dev/null)
    case "$exe" in
        *plasma-bigscreen-inputhandler*) RUNNING="$p"; RUNEXE="$exe";;
    esac
done
if [ -n "$RUNNING" ]; then
    case "$RUNEXE" in
        *dx|*plasma-bigscreen-inputhandler-dx) ok "running daemon is dx (pid $RUNNING)";;
        *) bad "running daemon is the STOCK binary (pid $RUNNING)";
           if [ $FIX = 1 ]; then
               kill "$RUNNING" 2>/dev/null; sleep 2
               env PATH="$HOME/.local/bin:/usr/local/bin:/usr/bin" \
                   systemd-run --user --unit=app-org.kde.plasma.bigscreen.inputhandler@dx \
                   "$IH_SHIM" >/dev/null 2>&1; sleep 3
               echo "  FIXED respawned dx daemon"; REPAIRED=$((REPAIRED+1))
           fi;;
    esac
else
    bad "no inputhandler daemon running"
    if [ $FIX = 1 ]; then
        env PATH="$HOME/.local/bin:/usr/local/bin:/usr/bin" \
            systemd-run --user --unit=app-org.kde.plasma.bigscreen.inputhandler@dx \
            "$IH_SHIM" >/dev/null 2>&1; sleep 3
        echo "  FIXED started dx daemon"; REPAIRED=$((REPAIRED+1))
    fi
fi

# stale stock-ExecStart transient units: they respawn the stock binary and
# clobber the rc file — must not exist.
STALE=0
for u in $(systemctl --user list-units --all 2>/dev/null \
           | grep -o "app-org.kde.plasma.bigscreen.inputhandler@[0-9a-f]*\.service"); do
    systemctl --user show -p ExecStart --value "$u" 2>/dev/null | grep -q "^/usr/bin/plasma-bigscreen-inputhandler" && STALE=1
done
if [ "$STALE" = 0 ]; then ok "no stock-ExecStart transient units"; else
    bad "stock-ExecStart transient unit alive (clobbers settings)"
    if [ $FIX = 1 ]; then
        for u in $(systemctl --user list-units --all 2>/dev/null \
                   | grep -o "app-org.kde.plasma.bigscreen.inputhandler@[0-9a-f]*\.service"); do
            systemctl --user show -p ExecStart --value "$u" 2>/dev/null | grep -q "^/usr/bin/plasma-bigscreen-inputhandler" \
                && systemctl --user stop "$u"
        done
        echo "  FIXED stopped stock transient units"; REPAIRED=$((REPAIRED+1))
    fi
fi

[ -f "$HOME/.config/systemd/user/plasma-kded6.service.d/override.conf" ] \
    && ok "kded6 PATH shim override" || bad "kded6 PATH override missing"

# ---------------------------------------------------------- controller ------
section "controller / cursor navigation"
PROPS=$(busctl --user get-property org.kde.plasma.bigscreen.inputhandler \
        /InputHandler org.kde.plasma.bigscreen.inputhandler \
        pointerNavigationEnabled pointerStep 2>/dev/null)
PN=$(echo "$PROPS" | sed -n 1p | awk '{print $2}')
INTENT=$(cat "$HOME/.local/state/dx/cursor-nav-intent" 2>/dev/null)
if [ -n "$INTENT" ]; then
    ok "intent file: pointerNavigationEnabled=$INTENT (authority)"
else
    warn "intent file not created yet (set the toggle once in Quick Settings)"
fi
grep -qi "PointerNavigationEnabled=$INTENT" "$HOME/.config/plasma-bigscreen-inputhandlerrc" 2>/dev/null \
    || { warn "rc file drifted from intent (KConfig race healed at next daemon start)"; }
[ "$PN" = "$INTENT" ] && ok "daemon matches intent ($INTENT)" \
    || { bad "daemon: pointerNavigationEnabled=$PN (intent=$INTENT)";
         if [ $FIX = 1 ]; then
             busctl --user set-property org.kde.plasma.bigscreen.inputhandler \
                 /InputHandler org.kde.plasma.bigscreen.inputhandler \
                 pointerNavigationEnabled "b" "$INTENT" 2>/dev/null
             echo "  FIXED daemon reconciled to intent"; REPAIRED=$((REPAIRED+1))
         fi; }

grep -q "QML_IMPORT_PATH" "$HOME/.config/systemd/user/plasma-plasmashell.service.d/override.conf" 2>/dev/null \
    && ok "plasmashell QML_IMPORT_PATH override" || bad "plasmashell override missing"
[ -f "$HOME/.local/share/plasma-bigscreen-qml/org/kde/bigscreen/controllerhandler/libcontrollerhandlerplugin.so" ] \
    && ok "dx controllerhandler QML module installed" || bad "controllerhandler module missing"

# ------------------------------------------------------------- upstream -----
section "upstream PR plumbing"
python3 - "$HOME" <<'PY' 2>/dev/null
import dbus, sys
b = dbus.SessionBus()
ps = dbus.Interface(b.get_object("org.freedesktop.impl.portal.PermissionStore",
                                 "/org/freedesktop/impl/portal/PermissionStore"),
                    "org.freedesktop.impl.portal.PermissionStore")
row = ps.Lookup("kde-authorized", "remote-desktop")[1]
have = any(str(k).endswith("inputhandler") for k in row)
print("ok    remote-desktop portal permission" if have else "FAIL  portal permission missing")
PY

echo
echo "---------------------------------"
echo "PASS: $PASS   FAIL: $FAIL   REPAIRED: $REPAIRED"
[ "$FAIL" = 0 ] && echo "dx stack healthy" || echo "run with --fix to repair, or see messages above"
exit 0
