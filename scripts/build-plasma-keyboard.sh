#!/usr/bin/env bash
# dx: plasma-keyboard preview kit
#
# Rebuilds plasma-keyboard with the dx patches (centered candidate strip,
# predictive en_US input method, press-and-hold backspace auto-repeat, key
# glyph hover/focus zoom, and bright-accent focus color inversion),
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

# Key content zoom + focus-background color inversion for the OSK style.
# Zoom applies only to the primary glyph/icon; corner labels stay inside the
# focus ring instead of being pushed out by the scaled content item.
python3 - "$STYLE_DIR/style.qml" <<'PYEOF'
import re
import sys
from pathlib import Path

p = Path(sys.argv[1])
s = p.read_text()

if "import org.kde.bigscreen.shell as BigscreenShell" not in s:
    needle = "import org.kde.plasma.keyboard\n"
    assert needle in s, "plasma-keyboard import not found"
    s = s.replace(needle, "import org.kde.bigscreen.shell as BigscreenShell\n\n" + needle, 1)

helper = '''
    // Scale only the main key glyph/icon/label when hovered or reached with
    // remote/keyboard arrow navigation. Corner labels (top-row digits, settings
    // icon) stay fixed so zooming never pushes them under the focus ring.
    function keyContentScale(keyPanel) {
        if (!keyPanel || !keyPanel.control || !keyPanel.control.enabled) {
            return 1.0;
        }
        if (!BigscreenShell.Settings.focusZoomEnabled) {
            return 1.0;
        }
        if (keyPanel.hovered || keyPanel.control.pressed) {
            return 1.12;
        }
        if (isKeyFocused(keyPanel)) {
            return 1.12;
        }
        return 1.0;
    }

    function _linearizeChannel(value) {
        return value <= 0.04045 ? value / 12.92 : Math.pow((value + 0.055) / 1.055, 2.4);
    }

    function _relativeLuminance(color) {
        return 0.2126 * _linearizeChannel(color.r)
            + 0.7152 * _linearizeChannel(color.g)
            + 0.0722 * _linearizeChannel(color.b);
    }

    readonly property color keyFocusAccentColor: Kirigami.Theme.highlightColor
    readonly property bool keyFocusAccentIsBright: currentStyle._relativeLuminance(keyFocusAccentColor) > 0.5

    function isKeyFocused(keyPanel) {
        return !!(keyPanel && keyPanel.control
            && keyboard.navigationModeActive
            && keyboard.navigationHighlight
            && keyboard.navigationHighlight.highlightItem === keyPanel.control);
    }

    function keyFocusBackgroundActive(keyPanel) {
        return !!(keyPanel && keyPanel.control && keyPanel.control.enabled
            && BigscreenShell.Settings.focusBackgroundEnabled
            && isKeyFocused(keyPanel));
    }

    function keyFocusContentInverted(keyPanel) {
        return keyFocusBackgroundActive(keyPanel)
            && !keyPanel.control.pressed
            && keyFocusAccentIsBright;
    }

    function keyBackgroundColor(keyPanel) {
        if (!keyPanel || !keyPanel.control) {
            return theme.normalKeyBackgroundColor;
        }
        if (keyPanel.control.pressed) {
            return theme.normalKeyPressedBackgroundColor;
        }
        if (keyFocusBackgroundActive(keyPanel)) {
            return keyFocusAccentColor;
        }
        if (keyPanel.control.highlighted) {
            return theme.highlightedKeyBackgroundColor;
        }
        return theme.normalKeyBackgroundColor;
    }

    function keyContentColor(keyPanel, fallback) {
        return keyFocusContentInverted(keyPanel) ? "#000000" : (fallback || theme.keyTextColor);
    }
'''
needle = "    id: currentStyle\n"
if "function keyContentScale(" not in s:
    assert needle in s, "KeyboardStyle id not found"
    s = s.replace(needle, needle + helper, 1)
else:
    start = s.index("\n    // Scale only the main key glyph")
    end = s.index("    readonly property bool compactSelectionList:", start)
    s = s[:start] + helper + "\n" + s[end:]

# Remove any scale/Behavior lines from earlier revisions before applying the
# per-glyph scaling below.
s = re.sub(r"^[ \t]*scale: currentStyle\.keyContentScale\([^)]*\)\n", "", s, flags=re.M)
s = re.sub(r"^[ \t]*Behavior on scale \{ NumberAnimation \{[^\n]*\} \}\n", "", s, flags=re.M)

panel_ids = [
    "keyPanel", "backspaceKeyPanel", "languageKeyPanel", "enterKeyPanel",
    "hideKeyPanel", "shiftKeyPanel", "spaceKeyPanel", "symbolKeyPanel",
    "modeKeyPanel", "handwritingKeyPanel",
]
for panel_id in panel_ids:
    pattern = re.compile(
        r"(\b" + re.escape(panel_id) + r": PlasmaKeyboard\.BreezeKeyPanel \{\n"
        r"        id: " + re.escape(panel_id) + r"\n)"
    )
    match = pattern.search(s)
    assert match, "panel not found: " + panel_id
    insert = ""
    head = s[match.end():match.end() + 300]
    if "property bool hovered: false" not in head:
        insert += "        property bool hovered: false\n"
    if f"color: currentStyle.keyBackgroundColor({panel_id})" not in head:
        insert += f"        color: currentStyle.keyBackgroundColor({panel_id})\n"
    if insert:
        s = s[:match.end()] + insert + s[match.end():]
    match = pattern.search(s)
    item_pos = s.index("\n        Item {\n", match.end())
    item_end = item_pos + len("\n        Item {\n")
    content_head = s[item_end:item_end + 600]
    if "HoverHandler {" not in content_head:
        snippet = (
            f"            HoverHandler {{\n"
            f"                onHoveredChanged: {panel_id}.hovered = hovered\n"
            f"            }}\n"
        )
        s = s[:item_end] + snippet + s[item_end:]

# Bind key content colors so focused/accent backgrounds invert cleanly.
# Labels and icons get a panel-aware color while keeping their existing fallbacks.
replacements = [
    ("keyPanel", "keySmallText", "theme.keySmallTextColor", "currentStyle.keyContentColor(keyPanel, theme.keySmallTextColor)"),
    ("keyPanel", "keyText", "theme.keyTextColor", "currentStyle.keyContentColor(keyPanel, theme.keyTextColor)"),
    ("enterKeyPanel", "enterKeyText", "theme.keyTextColor", "currentStyle.keyContentColor(enterKeyPanel, theme.keyTextColor)"),
    ("spaceKeyPanel", "spaceKeyText", "theme.keyTextColor", "currentStyle.keyContentColor(spaceKeyPanel, theme.keyTextColor)"),
    ("symbolKeyPanel", "symbolKeyText", "theme.keyTextColor", "currentStyle.keyContentColor(symbolKeyPanel, theme.keyTextColor)"),
    ("modeKeyPanel", "modeKeyText", "theme.keyTextColor", "currentStyle.keyContentColor(modeKeyPanel, theme.keyTextColor)"),
    ("modeKeyPanel", "modeKeyIndicator", "theme.modeKeyAccentColor", "currentStyle.keyContentColor(modeKeyPanel, theme.modeKeyAccentColor)"),
]
for panel_id, item_id, old_color, new_color in replacements:
    item_pattern = re.compile(r"(id: " + re.escape(item_id) + r"\b[\s\S]*?color: )" + re.escape(old_color) + r"\b")
    s, n = item_pattern.subn(lambda m: m.group(1) + new_color, s, count=1)
    assert n == 1, f"color binding not found for {item_id}"

for panel_id, icon_id in [
    ("backspaceKeyPanel", "backspaceKeyIcon"),
    ("languageKeyPanel", "languageKeyIcon"),
    ("enterKeyPanel", "enterKeyIcon"),
    ("hideKeyPanel", "hideKeyIcon"),
    ("shiftKeyPanel", "shiftKeyIcon"),
    ("handwritingKeyPanel", "hwrKeyIcon"),
]:
    item_pattern = re.compile(r"(id: " + re.escape(icon_id) + r"\n)")
    match = item_pattern.search(s)
    assert match, f"icon not found: {icon_id}"
    insert_at = match.end()
    indent = "                "
    if f"color: currentStyle.keyContentColor({panel_id})" not in s[insert_at:insert_at + 700]:
        s = s[:insert_at] + f"{indent}color: currentStyle.keyContentColor({panel_id})\n" + s[insert_at:]

# Scale only the primary key content, leaving corner labels untouched.
scale_targets = [
    ("keyPanel", "keyText"),
    ("backspaceKeyPanel", "backspaceKeyIcon"),
    ("languageKeyPanel", "languageKeyIcon"),
    ("enterKeyPanel", "enterKeyBackground"),
    ("hideKeyPanel", "hideKeyIcon"),
    ("shiftKeyPanel", "shiftKeyIcon"),
    ("spaceKeyPanel", "spaceKeyText"),
    ("symbolKeyPanel", "symbolKeyText"),
    ("modeKeyPanel", "modeKeyText"),
    ("handwritingKeyPanel", "hwrKeyIcon"),
]
for panel_id, target_id in scale_targets:
    target_pattern = re.compile(r"(id: " + re.escape(target_id) + r"\n)")
    matches = list(target_pattern.finditer(s))
    assert len(matches) == 1, f"scale target not unique: {target_id} ({len(matches)})"
    insert_at = matches[0].end()
    # Match existing indentation on the id line.
    line_start = s.rfind("\n", 0, matches[0].start()) + 1
    indent = re.match(r"[ \t]*", s[line_start:]).group(0)
    snippet = (
        f"{indent}scale: currentStyle.keyContentScale({panel_id})\n"
        f"{indent}Behavior on scale {{ NumberAnimation {{ duration: BigscreenShell.Settings.reduceMotion ? 0 : 120; easing.type: Easing.OutCubic }} }}\n"
    )
    s = s[:insert_at] + snippet + s[insert_at:]

p.write_text(s)
print("updated", p)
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
sed -i "s|^Exec=.*|Exec=env QML_IMPORT_PATH=$HOME/.local/share/plasma-keyboard-style:$HOME/.local/share/plasma-bigscreen-qml $BIN|" "$DESKTOP_USER"
kwriteconfig6 --notify --file kwinrc --group Wayland --key InputMethod "$DESKTOP_USER"
kbuildsycoca6 >/dev/null

# ---------------------------------------------------------------------------
# 6. Spawn the new keyboard
# ---------------------------------------------------------------------------
# KWin caches the InputMethod desktop entry and respawns a crashed keyboard
# process automatically. Use SIGKILL (not SIGSEGV, which spawns drkonqi's
# crash viewer) and target the actual executable paths rather than the
# 15-char-truncated comm name.
qdbus org.kde.KWin /KWin reconfigure >/dev/null 2>&1 || true
KB_PIDS=$(pgrep -f "^$BIN$|^/usr/bin/plasma-keyboard$" || true)
if [ -n "$KB_PIDS" ]; then
    kill -KILL $KB_PIDS || true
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
