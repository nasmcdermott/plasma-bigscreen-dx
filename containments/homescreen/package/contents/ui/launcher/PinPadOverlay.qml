/*
    SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
    SPDX-License-Identifier: GPL-2.0-or-later
*/

import QtQuick
import QtQuick.Window
import QtQuick.Controls as QQC2
import QtQuick.Layouts

import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen
import org.kde.private.biglauncher

/**
 * PinPadOverlay - the parental PIN gate, keyboard/remote/gamepad first.
 *
 * Modes:
 *   verify - gate an action (app launch) behind the configured PIN
 *   create - set a new PIN (enter + confirm; saved via ParentalControl,
 *            which elevates through pkexec when the file is root-owned)
 *
 * Exit path is defined up front: Back/Escape cancels and restores the focus
 * item that had focus when the pad opened; inside the confirm phase of
 * create, Back returns to typing instead of leaving. No mouse is ever
 * needed: digits are an arrow-navigable focus chain, OK presses the focused
 * tile, Enter submits from any tile.
 */
Bigscreen.SidebarOverlay {
    id: root

    // ParentalControl singleton, injected so the harness can stub it.
    required property var parental

    property int mode: PinPadOverlay.Mode.Verify
    property string targetName: ""

    enum Mode { Verify, Create }

    // First phase of create: true = typing the PIN, false = confirming it
    property bool createTyping: true
    property string stagedPin: ""

    property string entry: ""
    property string message: ""
    property bool errorState: false

    property Item restoreFocusItem
    property var _verifyCallback: null

    // Emitted after a create-mode save succeeded; the launcher shows the OSD.
    signal pinSet()

    property var openFocusItem: digitGrid.firstTile

    function restoreFocus() {
        if (restoreFocusItem && !padContains(restoreFocusItem)) {
            restoreFocusItem.forceActiveFocus();
        } else if (restoreFocusItem) {
            // stale (inside the pad): hand focus to the window content root
            const w = root.contentItem ? root.contentItem.window : null;
            if (w && w.contentItem) w.contentItem.forceActiveFocus();
        }
        restoreFocusItem = null;
    }

    // Kept in sync by the tiles' onFocusChanged (reading child activeFocus
    // from a loop is unreliable; the tile knows its own state).
    property bool padHasFocus: false
    function padHasFocus() { return padHasFocus; }

    // True when `item` lives inside this pad's content tree.
    function padContains(item) {
        let it = item;
        while (it) {
            if (it === root.contentItem) return true;
            it = it.parent;
        }
        return false;
    }

    onClosed: restoreFocus()
    // The sidebar's `opened` only fires after its 400ms slide-in; a user (or
    // harness) keypress lands earlier. Focus the grid the moment the pad
    // shows, and re-focus on opened ONLY if focus isn't already inside the
    // pad — otherwise we'd yank focus back mid-navigation.
    onVisibleChanged: {
        if (visible) {
            digitGrid.firstTile.forceActiveFocus();
            regrabTimer.restart();
        }
    }
    onOpened: if (!padHasFocus) digitGrid.firstTile.forceActiveFocus()
    // Self-heal: if the pad is open but no tile holds focus (popup steering,
    // stale orphan focus from a previous open), snap back to the grid.
    onPadHasFocusChanged: if (visible && opened && !padHasFocus) digitGrid.firstTile.forceActiveFocus()

    Timer {
        id: regrabTimer
        interval: 80
        // Unconditional regrab: window focus can sit on an orphaned tile from
        // a previous open (padHasFocus then reads stale-true), so the flag
        // guard alone can't detect this case.
        onTriggered: {
            if (root.visible) digitGrid.firstTile.forceActiveFocus();
        }
    }

    function requestVerify(name, callback) {
        root.mode = PinPadOverlay.Mode.Verify;
        root.targetName = name ?? "";
        root._verifyCallback = callback ?? null;
        // Remember where focus came from so close can hand it back (an empty
        // handoff leaves window focus on this pad's hiding tiles — an orphan
        // that swallows keys until the next launch refocuses something).
        const w = root.contentItem ? root.contentItem.window : null;
        const afi = w ? w.activeFocusItem : null;
        if (afi && !padContains(afi)) root.restoreFocusItem = afi;
        root.open();
    }

    function requestCreate() {
        root.mode = PinPadOverlay.Mode.Create;
        root.createTyping = true;
        root.stagedPin = "";
        root.entry = "";
        root.message = i18n("Create a PIN (4-8 digits)");
        root.errorState = false;
        root.open();
    }

    function pressDigit(d) {
        Bigscreen.NavigationSoundEffects.playClickedSound();
        if (root.entry.length >= root.maxLen) {
            return;
        }
        root.entry += d;
        root.errorState = false;
    }

    function backspace() {
        Bigscreen.NavigationSoundEffects.playClickedSound();
        root.entry = root.entry.slice(0, -1);
        root.errorState = false;
    }

    function clearEntry() {
        Bigscreen.NavigationSoundEffects.playClickedSound();
        root.entry = "";
        root.errorState = false;
    }

    function fail(msg) {
        Bigscreen.NavigationRumble.playCancelRumble();
        root.message = msg;
        root.errorState = true;
        root.entry = "";
    }

    // Programmatic submit (what the ✓ tile and full-length auto-submit call).
    function submit() {
        Bigscreen.NavigationSoundEffects.playClickedSound();
        if (root.entry.length < root.minLen) {
            root.fail(i18n("PIN must be at least %1 digits", root.minLen));
            return;
        }
        if (root.mode === PinPadOverlay.Mode.Verify) {
            if (root.parental.verifyPin(root.entry)) {
                root.entry = "";
                close();
                if (root._verifyCallback) {
                    const cb = root._verifyCallback;
                    root._verifyCallback = null;
                    cb();
                }
            } else {
                root.fail(i18n("Wrong PIN"));
            }
            return;
        }
        if (root.createTyping) {
            root.stagedPin = root.entry;
            root.createTyping = false;
            root.entry = "";
            root.message = i18n("Confirm the PIN");
            root.errorState = false;
            return;
        }
        if (root.entry !== root.stagedPin) {
            root.createTyping = true;
            root.stagedPin = "";
            root.entry = "";
            root.fail(i18n("PINs didn't match — start over"));
            root.message = i18n("Create a PIN (4-8 digits)");
            return;
        }
        const result = root.parental.installPin(root.entry);
        root.entry = "";
        if (result === "ok") {
            close();
            root.pinSet();
        } else if (result === "denied") {
            root.fail(i18n("Authorization denied — PIN not saved"));
        } else {
            root.fail(i18n("Could not save PIN: %1", result.replace("error:", "")));
        }
    }

    // Back/Escape closes via SidebarOverlay's BackHandler — the defined exit
    // path. cancel() is the programmatic form.
    function cancel() {
        Bigscreen.NavigationSoundEffects.playClickedSound();
        root.entry = "";
        close();
    }

    readonly property int maxLen: 8
    readonly property int minLen: 4

    content: ColumnLayout {
        spacing: Kirigami.Units.largeSpacing

        Kirigami.Heading {
            level: 3
            Layout.fillWidth: true
            horizontalAlignment: Text.AlignHCenter
            text: root.mode === PinPadOverlay.Mode.Create
                ? (root.createTyping ? i18n("Create PIN") : i18n("Confirm PIN"))
                : (root.targetName.length > 0 ? i18n("Unlock %1", root.targetName)
                                              : i18n("Enter PIN"))
        }

        // Masked entry row
        QQC2.Label {
            id: dotsLabel
            Layout.alignment: Qt.AlignHCenter
            font.pixelSize: Kirigami.Units.gridUnit * 2
            font.letterSpacing: Kirigami.Units.gridUnit * 0.6
            color: root.errorState ? Kirigami.Theme.negativeTextColor : Kirigami.Theme.textColor
            opacity: root.entry.length > 0 ? 1 : 0.4
            text: {
                let dots = "";
                for (let i = 0; i < root.entry.length; ++i) {
                    dots += "\u25CF";
                }
                return dots.length > 0 ? dots : "\u2022 \u2022 \u2022 \u2022";
            }
        }

        QQC2.Label {
            Layout.alignment: Qt.AlignHCenter
            Layout.fillWidth: true
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
            color: root.errorState ? Kirigami.Theme.negativeTextColor : Kirigami.Theme.disabledTextColor
            text: root.message
        }

        GridLayout {
            id: digitGrid
            Layout.alignment: Qt.AlignHCenter
            columns: 3
            columnSpacing: Kirigami.Units.smallSpacing
            rowSpacing: Kirigami.Units.smallSpacing

            property Item firstTile: tile11
                property Item submitTile: tileSubmit

            component PinTile: QQC2.AbstractButton {
                id: tile

                property string label
                property string actionId
                property string digit
                property int row
                property int col

                implicitWidth: Kirigami.Units.gridUnit * 3.5
                implicitHeight: implicitWidth

                contentItem: QQC2.Label {
                    text: tile.label
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: Kirigami.Units.gridUnit * 1.3
                    color: tile.visualFocus ? Kirigami.Theme.highlightedTextColor : Kirigami.Theme.textColor
                }
                background: Rectangle {
                    radius: width / 2
                    color: tile.visualFocus ? Kirigami.Theme.highlightColor : Kirigami.Theme.alternateBackgroundColor
                    border.color: tile.visualFocus ? Kirigami.Theme.highlightColor : Kirigami.Theme.separatorColor
                    border.width: tile.visualFocus ? 2 : 1
                }

                onFocusChanged: root.padHasFocus = focus

                function neighbor(rowOffset: int, colOffset: int) {
                    const kids = tile.parent.children;
                    for (let i = 0; i < kids.length; ++i) {
                        const c = kids[i];
                        if (c instanceof PinTile && c.row === tile.row + rowOffset
                            && c.col === tile.col + colOffset) {
                            return c;
                        }
                    }
                    return null;
                }

                // Remote number keys enter digits from any focused tile
                Keys.onPressed: (event) => {
                    const ch = event.text;
                    if (ch >= "0" && ch <= "9") {
                        root.pressDigit(ch);
                        event.accepted = true;
                    }
                }
                Keys.onReturnPressed: (event) => { root.pressTile(tile); event.accepted = true; }
                Keys.onEnterPressed: (event) => { root.pressTile(tile); event.accepted = true; }
                Keys.onSpacePressed: (event) => { root.pressTile(tile); event.accepted = true; }
                Keys.onLeftPressed: (event) => { const n = tile.neighbor(0, -1); if (n) { n.forceActiveFocus(); event.accepted = true; } }
                Keys.onRightPressed: (event) => { const n = tile.neighbor(0, 1); if (n) { n.forceActiveFocus(); event.accepted = true; } }
                Keys.onUpPressed: (event) => { const n = tile.neighbor(-1, 0); if (n) { n.forceActiveFocus(); event.accepted = true; } }
                Keys.onDownPressed: (event) => { const n = tile.neighbor(1, 0); if (n) { n.forceActiveFocus(); event.accepted = true; } }
                onClicked: root.pressTile(tile)
            }

            PinTile { id: tile11; label: "1"; digit: "1"; row: 0; col: 0; Layout.row: 0; Layout.column: 0 }
            PinTile { label: "2"; digit: "2"; row: 0; col: 1; Layout.row: 0; Layout.column: 1 }
            PinTile { label: "3"; digit: "3"; row: 0; col: 2; Layout.row: 0; Layout.column: 2 }
            PinTile { label: "4"; digit: "4"; row: 1; col: 0; Layout.row: 1; Layout.column: 0 }
            PinTile { label: "5"; digit: "5"; row: 1; col: 1; Layout.row: 1; Layout.column: 1 }
            PinTile { label: "6"; digit: "6"; row: 1; col: 2; Layout.row: 1; Layout.column: 2 }
            PinTile { label: "7"; digit: "7"; row: 2; col: 0; Layout.row: 2; Layout.column: 0 }
            PinTile { label: "8"; digit: "8"; row: 2; col: 1; Layout.row: 2; Layout.column: 1 }
            PinTile { label: "9"; digit: "9"; row: 2; col: 2; Layout.row: 2; Layout.column: 2 }
            PinTile { label: "C"; actionId: "clear"; row: 3; col: 0; Layout.row: 3; Layout.column: 0 }
            PinTile { label: "0"; digit: "0"; row: 3; col: 1; Layout.row: 3; Layout.column: 1 }
            PinTile { id: tileSubmit; label: "\u2713"; actionId: "submit"; row: 3; col: 2; Layout.row: 3; Layout.column: 2 }
        }
    }

    function pressTile(tile) {
        if (tile.digit !== "" && tile.digit !== undefined) {
            root.pressDigit(tile.digit);
        } else if (tile.actionId === "clear") {
            root.clearEntry();
        } else if (tile.actionId === "submit") {
            root.submit();
        }
    }
}
