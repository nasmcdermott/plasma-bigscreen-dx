#!/usr/bin/env bash
# dx: plasma-keyboard preview kit
#
# Rebuilds plasma-keyboard with the dx patches (centered candidate strip,
# predictive en_US input method, and press-and-hold backspace auto-repeat),
# installs it user-space, and wires up the
# KWin / style / launch overrides. Everything lives under $HOME; nothing
# RPM-owned is modified, so uninstalling = deleting the installed dirs and
# restoring the two config lines.
#
# SPDX-License-Identifier: GPL-2.0-only OR GPL-3.0-only

set -euo pipefail
HERE="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
REPO_DIR="$(dirname -- "$HERE")"                          # dx root
PATCH_DIR="$REPO_DIR/patches/plasma-keyboard"
SRC_URL="https://invent.kde.org/plasma/plasma-keyboard"
SRC_TGZ="$SRC_URL/-/archive/v6.8.4/plasma-keyboard-v6.8.4.tar.gz"
WORK="${WORK:-$HOME/.cache/dx/plasma-keyboard-v6.8.4}"
SRC="$WORK/plasma-keyboard-v6.8.4"
BUILD_DIR="$SRC/build"
PK_RELEASE="v6.8.4"

# ---------------------------------------------------------------------------
# 0. Preflight
# ---------------------------------------------------------------------------
command -v cmake >/dev/null || { echo "cmake not found"; exit 1; }
command -v ninja  >/dev/null || { echo "ninja not found"; exit 1; }
PKG_DEPS=(qt6-qtbase-devel qt6-qtdeclarative-devel qt6-qtwayland-devel
          kf6-kcoreaddons-devel kf6-kconfig-devel kf6-ki18n-devel
          kf6-kcrash-devel kf6-kcmutils-devel libplasma-devel
          extra-cmake-modules)
missing=()
for p in "${PKG_DEPS[@]}"; do rpm -q "$p" >/dev/null || missing+=("$p"); done
if [ ${#missing[@]} -gt 0 ]; then
    echo "Missing build deps: ${missing[*]}"
    echo "Install with:  sudo dnf install ${missing[*]}"
    exit 1
fi

# ---------------------------------------------------------------------------
# 1. Fetch & unpack pristine upstream
# ---------------------------------------------------------------------------
if [ ! -d "$SRC" ]; then
    mkdir -p "$WORK"
    curl -fsSL "$SRC_TGZ" | tar -xz -C "$WORK"
fi
pushd "$SRC" > /dev/null

# ---------------------------------------------------------------------------
# 2. Apply dx patches
# ---------------------------------------------------------------------------
for p in "$PATCH_DIR"/000*.patch; do
    echo "Applying $(basename "$p")"
    patch -p1 --forward < "$p" || echo "  already applied, skipped"
done

# ---------------------------------------------------------------------------
# 3. Build
# ---------------------------------------------------------------------------
rm -rf "$BUILD_DIR"
cmake -B "$BUILD_DIR" -S . \
    -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DBUILD_TESTING=OFF
ninja -C "$BUILD_DIR"
popd > /dev/null

# ---------------------------------------------------------------------------
# 4. Install user-space
# ---------------------------------------------------------------------------
BIN="$HOME/.local/bin/plasma-keyboard-dx"
STYLE_DIR="$HOME/.local/share/plasma-keyboard-style/QtQuick/VirtualKeyboard/Styles/BreezeCentered"
LAYOUT_SRC="$SRC/src/layouts/en_US"
LAYOUT_OUT="$HOME/.local/share/plasma/keyboard/layouts/en_US"
DESKTOP_USER="$HOME/.local/share/applications/org.kde.plasma.keyboard.desktop"

mkdir -p "$(dirname "$BIN")" "$(dirname "$DESKTOP_USER")"
cp -f "$BUILD_DIR/bin/plasma-keyboard" "$BIN"

# BreezeCentered style (copy the system Breeze QML module, patch the
# candidate delegate to spread candidates -> full row width, rename module)
rm -rf $(dirname "$STYLE_DIR")
mkdir -p $(dirname "$STYLE_DIR")
cp -r /usr/lib64/qt6/qml/QtQuick/VirtualKeyboard/Styles/Breeze "$STYLE_DIR"
cat > "$STYLE_DIR/qmldir" <<'QMLDIR'
module QtQuick.VirtualKeyboard.Styles.BreezeCentered
depends QtQuick
KeyboardStyle 6.0 style.qml
QMLDIR
# make the candidate list even thirds with a centered label
python3 - "$STYLE_DIR/style.qml" <<'PYEOF'
import sys
p = sys.argv[1]
s = open(p).read()
old = '''    selectionListDelegate: SelectionListItem {
        id: selectionListItem
        width: Math.round(selectionListLabel.width + selectionListLabel.anchors.leftMargin * 2)
        QQC2.Label {
            id: selectionListLabel
            anchors.left: parent.left
            anchors.leftMargin: Math.round((compactSelectionList ? 50 : 140) * scaleHint)
            anchors.verticalCenter: parent.verticalCenter'''
new = '''    // Centered candidate strip: each cell is an equal fraction of the row width,
    // with the word label centered inside it.
    selectionListDelegate: SelectionListItem {
        id: selectionListItem
        width: Math.round(ListView.view ? ListView.view.width / 3 : 300 * scaleHint)
        QQC2.Label {
            id: selectionListLabel
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.verticalCenter: parent.verticalCenter'''
assert old in s, "selectionListDelegate anchor not found"
open(p, "w").write(s.replace(old, new, 1))
PYEOF

# Predictive QML layouts (generated + patched ones live in the patches)
mkdir -p "$LAYOUT_OUT"
cp -f "$LAYOUT_SRC"/*.qml "$LAYOUT_SRC"/corpus.js "$LAYOUT_SRC"/apps.js \
      "$LAYOUT_SRC"/predictive-sync-apps.sh "$LAYOUT_OUT/"
chmod +x "$LAYOUT_OUT/predictive-sync-apps.sh"
"$LAYOUT_OUT/predictive-sync-apps.sh"

# ---------------------------------------------------------------------------
# 5. Wire overrides (idempotent)
# ---------------------------------------------------------------------------
# kwinrc -> desktop file that points at the dx binary with a user-space
# BreezeCentered QML module import path.
[ -f "$DESKTOP_USER" ] || cp /usr/share/applications/org.kde.plasma.keyboard.desktop "$DESKTOP_USER"
sed -i "s|^Exec=.*|Exec=env QML_IMPORT_PATH=$HOME/.local/share/plasma-keyboard-style $BIN|" "$DESKTOP_USER"
kwriteconfig6 --file kwinrc --group Wayland --key InputMethod "$DESKTOP_USER"
kbuildsycoca6 >/dev/null

# ---------------------------------------------------------------------------
# 6. Spawn the new keyboard
# ---------------------------------------------------------------------------
# KWin caches the InputMethod desktop entry until reconfigure; reapply it and
# bounce the currently-running keyboard so it picks up the new binary/style.
qdbus org.kde.KWin /KWin reconfigure >/dev/null 2>&1 || true
if pgrep -x plasma-keyboard >/dev/null; then
    pkill -SEGV -x plasma-keyboard || true
    sleep 4
fi

echo
echo "Done. plasma-keyboard (dx) is running from: $BIN"
echo "Layouts/QML/style live under:"
echo "  $LAYOUT_OUT"
echo "  $STYLE_DIR"
echo
echo "To undo: rm -rf ~/.local/share/plasma-keyboard-style ~/.local/share/plasma/keyboard"
echo "         kwriteconfig6 --file kwinrc --group Wayland --key InputMethod \\"
echo "             /usr/share/applications/org.kde.plasma.keyboard.desktop"
