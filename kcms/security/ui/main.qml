// SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as QQC2

import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen

/**
 * Security page of the Bigscreen settings app: parental PIN.
 *
 * Follows the settings app design language (ScrollablePage +
 * ButtonDelegate rows, keyboard/gamepad navigable). PIN entry uses the
 * Fire-TV directional pad from the launcher: arrows enter the digits
 * shown on the ring, Menu flips 1-4 / 5-8 / 9-0, center (✓) submits,
 * Back deletes (and leaves edit mode when empty).
 *
 * Setting a PIN verifies the current one first, then requires admin
 * authorization (polkit dialog) to write the root-owned record.
 */
Kirigami.ScrollablePage {
    id: root

    title: i18n("Security")

    background: null
    leftPadding: Kirigami.Units.smallSpacing
    topPadding: Kirigami.Units.smallSpacing
    rightPadding: Kirigami.Units.smallSpacing
    bottomPadding: Kirigami.Units.smallSpacing

    property bool editing: false
    property bool verified: false
    property string entry: ""
    property string message: ""
    property bool messageIsError: false
    property bool hasPin: kcm.pinConfigured

    readonly property var digitPages: [["1", "2", "3", "4"], ["5", "6", "7", "8"], ["9", "0"]]
    property int page: 0

    function cyclePage() {
        root.page = (root.page + 1) % root.digitPages.length;
    }

    // Hold-OK page flip: tap submits; holding 700ms cycles pages.
    // (Key_Menu is a KGlobalAccel global — opens Tasks Overview — so the
    // remote's menu key never reaches this page; the hold is the path.)
    property int _okHoldCount: 0
    Timer {
        id: _okHoldTimer
        interval: 700
        onTriggered: {
            root._okHoldCount = 0;
            root.cyclePage();
        }
    }

    // The settings app hands focus to this page when it becomes active;
    // route it to the first selectable row (see Input page convention).
    onActiveFocusChanged: if (activeFocus && !root.editing) changeButton.forceActiveFocus()

    function pressDigit(d) {
        if (!root.editing || root.entry.length >= 8) {
            return;
        }
        root.entry += d;
        root.message = "";
    }

    function backspace() {
        root.entry = root.entry.slice(0, -1);
        root.message = "";
    }

    function stopEditing() {
        root.editing = false;
        root.verified = false;
        root.entry = "";
        root.page = 0;
        root.message = "";
        // Focus back on the Set/Change row
        changeButton.forceActiveFocus();
    }

    function submit() {
        if (root.entry.length < 4) {
            root.message = i18n("PIN must be at least 4 digits");
            root.messageIsError = true;
            return;
        }
        if (root.hasPin && !root.verified) {
            if (kcm.verifyPin(root.entry)) {
                root.verified = true;
                root.entry = "";
                root.message = i18n("Now enter the new PIN");
                root.messageIsError = false;
            } else {
                root.message = i18n("Incorrect PIN");
                root.messageIsError = true;
                root.entry = "";
            }
            return;
        }
        root.message = i18n("Authorizing…");
        root.messageIsError = false;
        const result = kcm.installPin(root.entry);
        if (result === "ok") {
            root.hasPin = true;
            root.message = i18n("PIN updated (admin authorized)");
            root.messageIsError = false;
            root.stopEditing();
        } else {
            root.message = i18n("Could not save PIN: %1", result.replace("error:", ""));
            root.messageIsError = true;
            root.entry = "";
        }
    }

    contentItem: ColumnLayout {
        spacing: 0

        QQC2.Label {
            Layout.fillWidth: true
            Layout.topMargin: Kirigami.Units.gridUnit
            Layout.bottomMargin: Kirigami.Units.smallSpacing
            text: i18n("Parental Controls PIN")
            font.pixelSize: Bigscreen.Units.headingFontPixelSize
        }

        QQC2.Label {
            Layout.fillWidth: true
            Layout.bottomMargin: Kirigami.Units.largeSpacing
            font.pixelSize: Bigscreen.Units.defaultFontPixelSize
            color: Kirigami.Theme.disabledTextColor
            wrapMode: Text.WordWrap
            text: root.hasPin
                ? i18n("Locked apps ask for your PIN when opened. Locking or unlocking an app requires the PIN; setting a new PIN also requires admin authorization.")
                : i18n("Set a PIN to enable app locking from the home screen. Setting it requires admin authorization.")
        }

        // Change/Set PIN row (gamepad selectable)
        Bigscreen.ButtonDelegate {
            id: changeButton
            raisedBackground: true
            Layout.fillWidth: true
            text: root.hasPin ? i18n("Change PIN") : i18n("Set PIN")
            description: root.hasPin
                ? i18n("Verify the current PIN, then enter a new one.")
                : i18n("Create a 4 to 8 digit PIN.")
            icon.name: "lock-symbolic"

            KeyNavigation.down: forgotButton.visible ? forgotButton : null

            onClicked: {
                root.editing = true;
                root.verified = false;
                root.entry = "";
                root.page = 0;
                root.message = "";
                root.messageIsError = false;
                padItem.forceActiveFocus();
            }
        }

        // Forgot PIN: admin password recovers the system; the (forgotten)
        // PIN is NOT required.
        Bigscreen.ButtonDelegate {
            id: forgotButton
            raisedBackground: true
            visible: root.hasPin
            Layout.fillWidth: true
            text: i18n("Forgot PIN")
            description: i18n("Reset with your admin password. Removes the PIN and all app locks need re-locking.")
            icon.name: "password-change-off"
            KeyNavigation.up: changeButton

            onClicked: {
                root.message = i18n("Authorizing admin reset…");
                root.messageIsError = false;
                const result = kcm.resetPin();
                if (result === "ok") {
                    root.hasPin = false;
                    root.message = i18n("PIN removed — admin authorized");
                    root.messageIsError = false;
                } else if (result === "denied") {
                    root.message = i18n("Admin authorization declined — PIN kept");
                    root.messageIsError = true;
                } else {
                    root.message = i18n("Could not reset PIN: %1", result.replace("error:", ""));
                    root.messageIsError = true;
                }
            }
        }

        QQC2.Label {
            visible: root.message.length > 0
            Layout.fillWidth: true
            Layout.topMargin: Kirigami.Units.smallSpacing
            wrapMode: Text.WordWrap
            text: root.message
            color: root.messageIsError ? Kirigami.Theme.negativeTextColor : Kirigami.Theme.positiveTextColor
        }

        // Directional pad — styled like the launcher's PinPadOverlay
        ColumnLayout {
            id: padColumn
            visible: root.editing
            Layout.fillWidth: true
            Layout.topMargin: Kirigami.Units.largeSpacing
            spacing: Kirigami.Units.largeSpacing

            QQC2.Label {
                Layout.alignment: Qt.AlignHCenter
                font.pixelSize: Bigscreen.Units.headingFontPixelSize
                color: Kirigami.Theme.textColor
                text: root.verified ? i18n("Enter the new PIN")
                       : (root.hasPin ? i18n("Enter your current PIN") : i18n("Create a PIN (4-8 digits)"))
            }

            // Masked entry row
            QQC2.Label {
                Layout.alignment: Qt.AlignHCenter
                font.pixelSize: Bigscreen.Units.defaultFontPixelSize * 2
                font.letterSpacing: Bigscreen.Units.defaultFontPixelSize * 0.6
                color: Kirigami.Theme.textColor
                opacity: root.entry.length > 0 ? 1 : 0.4
                text: {
                    let dots = "";
                    for (let i = 0; i < root.entry.length; ++i) {
                        dots += "\u25CF";
                    }
                    return dots.length > 0 ? dots : "\u2022 \u2022 \u2022 \u2022";
                }
            }

            Item {
                id: padItem
                Layout.alignment: Qt.AlignHCenter
                implicitWidth: Kirigami.Units.gridUnit * 13
                implicitHeight: implicitWidth
                focus: true
                KeyNavigation.up: cancelRow

                Keys.onPressed: (event) => {
                    const okKeys = event.key === Qt.Key_Return
                        || event.key === Qt.Key_Enter
                        || event.key === Qt.Key_Space;
                    if (okKeys) {
                        if (!event.isAutoRepeat) {
                            root._okHoldCount = 0;
                            _okHoldTimer.restart();
                        } else {
                            ++root._okHoldCount;
                        }
                        event.accepted = true;
                        return;
                    }
                    const ch = event.text;
                    if (ch >= "0" && ch <= "9") {
                        root.pressDigit(ch);
                        event.accepted = true;
                        return;
                    }
                    switch (event.key) {
                    case Qt.Key_Back: case Qt.Key_Escape: case Qt.Key_Backspace:
                        if (root.entry.length > 0) {
                            root.backspace();
                        } else {
                            root.stopEditing();
                        }
                        event.accepted = true;
                        return;
                    case Qt.Key_Menu:
                        if (!event.isAutoRepeat) root.cyclePage();
                        event.accepted = true;
                        return;
                    }
                    const page = root.digitPages[root.page];
                    let d = null;
                    if (event.key === Qt.Key_Up) d = page[0];
                    else if (event.key === Qt.Key_Right) d = page[1];
                    else if (event.key === Qt.Key_Down) d = page[2];
                    else if (event.key === Qt.Key_Left) d = page[3];
                    if (d !== null) {
                        root.pressDigit(d);
                        event.accepted = true;
                    }
                }
                Keys.onReleased: (event) => {
                    const okKeys = event.key === Qt.Key_Return
                        || event.key === Qt.Key_Enter
                        || event.key === Qt.Key_Space;
                    if (okKeys) {
                        if (event.isAutoRepeat) {
                            event.accepted = true;
                            return;
                        }
                        if (_okHoldTimer.running) {
                            _okHoldTimer.stop();
                            root.submit();
                        }
                        event.accepted = true;
                    }
                }

                readonly property real ringRadius:
                    (implicitWidth / 2) - Kirigami.Units.gridUnit * 1.75

                component PadTile: QQC2.AbstractButton {
                    id: tile
                    property string label
                    property bool isSubmit: false

                    implicitWidth: Kirigami.Units.gridUnit * 3.5
                    implicitHeight: implicitWidth

                    contentItem: QQC2.Label {
                        text: tile.label
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: Kirigami.Units.gridUnit * 1.3
                        color: tile.visualFocus
                            ? Kirigami.Theme.highlightedTextColor : Kirigami.Theme.textColor
                    }
                    background: Rectangle {
                        radius: width / 2
                        color: tile.visualFocus
                            ? Kirigami.Theme.highlightColor
                            : Kirigami.Theme.alternateBackgroundColor
                        border.color: tile.visualFocus
                            ? Kirigami.Theme.highlightColor
                            : (Kirigami.Theme.separatorColor ?? Kirigami.Theme.alternateBackgroundColor)
                        border.width: tile.visualFocus ? 2 : 1
                    }
                    onClicked: tile.isSubmit ? root.submit() : root.pressDigit(tile.label)
                }

                PadTile {
                    id: tileUp
                    label: (root.digitPages[root.page] ?? [])[0] ?? ""
                    x: padItem.width / 2 - width / 2
                    y: padItem.height / 2 - padItem.ringRadius - height / 2
                }
                PadTile {
                    id: tileRight
                    label: (root.digitPages[root.page] ?? [])[1] ?? ""
                    x: padItem.width / 2 + padItem.ringRadius - width / 2
                    y: padItem.height / 2 - height / 2
                }
                PadTile {
                    id: tileDown
                    label: (root.digitPages[root.page] ?? [])[2] ?? ""
                    x: padItem.width / 2 - width / 2
                    y: padItem.height / 2 + padItem.ringRadius - height / 2
                }
                PadTile {
                    id: tileLeft
                    label: (root.digitPages[root.page] ?? [])[3] ?? ""
                    x: padItem.width / 2 - padItem.ringRadius - width / 2
                    y: padItem.height / 2 - height / 2
                }
                PadTile {
                    label: "\u2713"
                    isSubmit: true
                    x: padItem.width / 2 - width / 2
                    y: padItem.height / 2 - height / 2
                }
            }

            // Page indicator
            QQC2.Label {
                Layout.alignment: Qt.AlignHCenter
                color: Kirigami.Theme.highlightColor
                font.bold: true
                text: root.page === 0 ? i18n("1\u20114")
                    : root.page === 1 ? i18n("5\u20118")
                    : i18n("9 \u00B7 0")
            }

            QQC2.Label {
                Layout.alignment: Qt.AlignHCenter
                Layout.fillWidth: true
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
                color: Kirigami.Theme.disabledTextColor
                font.pointSize: Kirigami.Theme.defaultFont.pointSize * 0.9
                text: i18n("Arrows type the shown digits \u00B7 Hold OK (\u2713) to flip pages \u00B7 Back deletes")
            }

            // Cancel row (gamepad selectable)
            Bigscreen.ButtonDelegate {
                id: cancelRow
                raisedBackground: true
                Layout.fillWidth: true
                text: i18n("Cancel")
                description: i18n("Discard the entry and leave edit mode.")
                icon.name: "dialog-cancel-symbolic"
                KeyNavigation.down: null

                onClicked: root.stopEditing()
            }
        }

        Item {
            Layout.fillHeight: true
        }
    }
}
