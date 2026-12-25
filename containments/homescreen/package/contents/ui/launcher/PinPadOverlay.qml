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
import org.kde.bigscreen.ui as BigscreenUI
import org.kde.private.biglauncher

/**
 * PinPadOverlay - the parental PIN gate, keyboard/remote/gamepad first.
 *
 * Modes:
 *   verify - gate an action (app launch) behind the configured PIN
 *   create - set a new PIN (enter + confirm; saved via ParentalControl to
 *            a user-owned file, no elevation needed)
 *
 * Exit path is defined up front: Back/Escape cancels and restores the focus
 * item that had focus when the pad opened; inside the confirm phase of
 * create, Back returns to typing instead of leaving.
 *
 * Universal input (Fire-TV-style): direction keys enter digits directly —
 * Up=1, Right=2, Down=3, Left=4, with key auto-repeat for repeats — so any
 * remote or gamepad works without a number row. Number keys 0-9 still work
 * when the device has them. Back deletes the last digit while entering,
 * closes when the entry is empty.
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

    // Fire-TV directional entry: directions enter digits directly, with key
    // auto-repeat for repeats — so any remote or gamepad works without a
    // number row. Digits come in pages (Menu flips): 1-4, then 5-8, then 9-0.
    // Number keys 0-9 also work when the device has them. Back deletes the
    // last digit while entering; closes when the entry is empty.
    property int page: 0
    readonly property var digitPages: [["1", "2", "3", "4"], ["5", "6", "7", "8"], ["9", "0"]]

    function cyclePage() {
        Bigscreen.NavigationSoundEffects.playClickedSound();
        root.page = (root.page + 1) % root.digitPages.length;
    }

    // Hold-OK page flip: tap submits; holding ~700ms cycles pages.
    // (Key_Menu is a KGlobalAccel global — Tasks Overview — so on a real
    // remote it never reaches the app; hold-OK is the input that works.)
    Timer {
        id: okHoldTimer
        interval: 700
        onTriggered: root.cyclePage()
    }

    function handleDirectionKey(key) {
        const page = root.digitPages[root.page] ?? [];
        switch (key) {
        case Qt.Key_Up: return page[0] ?? null;
        case Qt.Key_Right: return page[1] ?? null;
        case Qt.Key_Down: return page[2] ?? null;
        case Qt.Key_Left: return page[3] ?? null;
        }
        return null;
    }

    // Rebind the sidebar's BackHandler: active only when Back means 'close'
    // (empty entry, not in the create-confirm phase). While entering, Back
    // deletes the last digit / returns to typing instead.
    // The pad owns Back entirely: delete → return-to-typing → close. The
    // sidebar's BackHandler stays off while the pad is up so it can't
    // double-handle Escape.
    BigscreenUI.BackHandler.enabled: false

    // Confirm phase of create: Back pops back to typing rather than closing.
    readonly property bool backReturnsToTyping: root.mode === PinPadOverlay.Mode.Create
        && !root.createTyping

    function handleBackKey() {
        Bigscreen.NavigationSoundEffects.playClickedSound();
        if (root.entry.length > 0) {
            root.backspace();
        } else if (root.backReturnsToTyping) {
            root.createTyping = true;
            root.stagedPin = "";
            root.message = i18n("Create a PIN (4-8 digits)");
            root.errorState = false;
        } else {
            root.cancel();  // empty entry outside confirm phase: close the pad
        }
    }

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
            ring.firstTile.forceActiveFocus();
            regrabTimer.restart();
        }
    }
    onOpened: if (!padHasFocus) ring.firstTile.forceActiveFocus()
    // Self-heal: if the pad is open but no tile holds focus (popup steering,
    // stale orphan focus from a previous open), snap back to the grid.
    onPadHasFocusChanged: if (visible && opened && !padHasFocus) ring.firstTile.forceActiveFocus()

    Timer {
        id: regrabTimer
        interval: 80
        // Unconditional regrab: window focus can sit on an orphaned tile from
        // a previous open (padHasFocus then reads stale-true), so the flag
        // guard alone can't detect this case.
        onTriggered: {
            if (root.visible) ring.firstTile.forceActiveFocus();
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
                if (root.showPin) return root.entry;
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

        // Page indicator (Menu flips 1-4 → 5-8 → 9-0)
        QQC2.Label {
            Layout.alignment: Qt.AlignHCenter
            color: Kirigami.Theme.highlightColor
            font.bold: true
            text: root.page === 0 ? i18n("1\u20114")
                : root.page === 1 ? i18n("5\u20118")
                : i18n("9 · 0")
        }

        // Direction-entry hint (Fire-TV-style: any remote works)
        QQC2.Label {
            Layout.alignment: Qt.AlignHCenter
            Layout.fillWidth: true
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
            color: Kirigami.Theme.disabledTextColor
            font.pointSize: Kirigami.Theme.defaultFont.pointSize * 0.9
            text: i18n("Arrows type the shown digits · Hold OK to flip pages · Back deletes")
        }

        // Fire-TV directional ring: 1 up, 2 right, 3 down, 4 left, 0 center.
        // Visual echo of the input model — the direction keys type digits
        // from anywhere; no focus navigation is needed. Digits 5\u20119 don't
        // fit a D-pad and use the small row below (or a number key).
        Item {
            id: ring
            Layout.alignment: Qt.AlignHCenter
            implicitWidth: Kirigami.Units.gridUnit * 13
            implicitHeight: implicitWidth

            property Item firstTile: tileUp
                property Item submitTile: tileSubmit

            // OK (Return/Enter/Space) lives here, above the tiles, so no
            // tile handles it: unhandled key events bubble up. A tap
            // submits; holding ~700ms flips digit pages.
            Keys.onPressed: (event) => {
                const ok = event.key === Qt.Key_Return
                    || event.key === Qt.Key_Enter
                    || event.key === Qt.Key_Space;
                if (ok && !event.isAutoRepeat) {
                    okHoldTimer.restart();
                    event.accepted = true;
                }
            }
            Keys.onReleased: (event) => {
                const ok = event.key === Qt.Key_Return
                    || event.key === Qt.Key_Enter
                    || event.key === Qt.Key_Space;
                if (ok && !event.isAutoRepeat) {
                    if (okHoldTimer.running) {
                        okHoldTimer.stop();
                        root.submit();
                    }
                    event.accepted = true;
                }
            }

            // Plain Item + MouseArea, NOT AbstractButton: controls consume
            // Return/Enter/Space presses before Keys handlers, which broke
            // tap-to-submit. Item passes key events straight to Keys.
            component PinTile: Item {
                id: tile

                property string label
                property string actionId
                property string digit
                // Small tiles for the bottom row; the ring uses the full size.
                property bool small: false

                implicitWidth: small ? Kirigami.Units.gridUnit * 2.6 : Kirigami.Units.gridUnit * 3.5
                implicitHeight: implicitWidth

                Rectangle {
                    radius: width / 2
                    anchors.fill: parent
                    color: tile.activeFocus ? Kirigami.Theme.highlightColor : Kirigami.Theme.alternateBackgroundColor
                    border.color: tile.activeFocus ? Kirigami.Theme.highlightColor : Kirigami.Theme.alternateBackgroundColor
                    border.width: tile.activeFocus ? 2 : 1
                }
                QQC2.Label {
                    anchors.fill: parent
                    text: tile.label
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: Kirigami.Units.gridUnit * 1.3
                    color: tile.activeFocus ? Kirigami.Theme.highlightedTextColor : Kirigami.Theme.textColor
                }
                MouseArea {
                    anchors.fill: parent
                    onClicked: root.pressTile(tile)
                }

                onFocusChanged: root.padHasFocus = focus

                // Digits (number row), directions, Back, Menu. OK/submit is
                // handled at the ring level so it always sees press+release.
                Keys.onPressed: (event) => {
                    const ch = event.text;
                    if (ch >= "0" && ch <= "9") {
                        root.pressDigit(ch);
                        event.accepted = true;
                        return;
                    }
                    if (event.key === Qt.Key_Escape || event.key === Qt.Key_Back) {
                        root.handleBackKey();
                        event.accepted = true;
                        return;
                    }
                    if (event.key === Qt.Key_Menu) {
                        if (!event.isAutoRepeat) root.cyclePage();
                        event.accepted = true;
                        return;
                    }
                    const digit = root.handleDirectionKey(event.key);
                    if (digit !== null) {
                        root.pressDigit(digit);
                        event.accepted = true;
                    } else {
                        // Let OK/Enter/Space (and anything else) bubble to ring
                        event.accepted = false;
                    }
                }
            }

            readonly property real radius: (implicitWidth / 2) - Kirigami.Units.gridUnit * 1.75

            // Labels trail the active page so a tile always displays the
            // digit it enters. The center is submit (✓) on every page; page
            // 3's right slot is "0" so a D-pad alone reaches every digit.
            PinTile {
                id: tileUp
                readonly property string s: (root.digitPages[root.page] ?? [])[0] ?? ""
                label: s; digit: s
                x: ring.width / 2 - width / 2
                y: ring.height / 2 - ring.radius - height / 2
            }
            PinTile {
                id: tileRight
                readonly property string s: (root.digitPages[root.page] ?? [])[1] ?? ""
                label: s; digit: s
                x: ring.width / 2 + ring.radius - width / 2
                y: ring.height / 2 - height / 2
            }
            PinTile {
                id: tileDown
                readonly property string s: (root.digitPages[root.page] ?? [])[2] ?? ""
                label: s; digit: s
                x: ring.width / 2 - width / 2
                y: ring.height / 2 + ring.radius - height / 2
            }
            PinTile {
                id: tileLeft
                readonly property string s: (root.digitPages[root.page] ?? [])[3] ?? ""
                label: s; digit: s
                x: ring.width / 2 - ring.radius - width / 2
                y: ring.height / 2 - height / 2
            }
            PinTile {
                id: tileZero
                label: "\u2713"; actionId: "submit"
                x: ring.width / 2 - width / 2
                y: ring.height / 2 - height / 2
            }

        }

        // Pointer-only extras: visible page toggle (Menu key does the same on
        // a remote), backspace and submit.
        Row {
            Layout.alignment: Qt.AlignHCenter
            spacing: Kirigami.Units.smallSpacing

            PinTile {
                label: root.page === 0 ? "5\u20118"
                    : root.page === 1 ? "9·0"
                    : "1\u20114"
                actionId: "page"
                small: true
            }
            PinTile { id: tileC; label: "\u232B"; actionId: "clear"; small: true }
            PinTile { id: tileSubmit; label: "\u2713"; actionId: "submit"; small: true }
        }
    }

    function pressTile(tile) {
        if (tile.digit !== "" && tile.digit !== undefined) {
            root.pressDigit(tile.digit);
        } else if (tile.actionId === "clear") {
            root.backspace();
        } else if (tile.actionId === "submit") {
            root.submit();
        } else if (tile.actionId === "page") {
            root.cyclePage();
        }
    }

    // Briefly reveal the entered PIN (Fire TV's "(i)") — the menu key,
    // a long OK hold, or clicking the dots shows them for 2.5s.
    property bool showPin: false
    function showPinMomentarily() {
        root.showPin = true;
        showPinTimer.restart();
    }

    Timer {
        id: showPinTimer
        interval: 2500
        onTriggered: root.showPin = false
    }
}
