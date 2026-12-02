// SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as QQC2

import org.kde.kirigami as Kirigami

/**
 * Security page of the Bigscreen settings app: parental PIN.
 *
 * Fire-TV-style directional entry, same as the launcher pad:
 *  - arrows enter the digits shown on the ring (Menu flips 1-4 / 5-8 / 9-0)
 *  - center (✓) submits; Back deletes, and Back on empty leaves the edit
 *  - Setting/changing the PIN requires admin authorization (polkit).
 */
Kirigami.ScrollablePage {
    id: root

    title: i18n("Security")

    property bool editing: false
    property bool hasPin: kcm.pinConfigured
    property string entry: ""
    property string message: ""

    readonly property var digitPages: [["1", "2", "3", "4"], ["5", "6", "7", "8"], ["9", "0"]]
    property int page: 0

    implicitWidth: Kirigami.Units.gridUnit * 30
    implicitHeight: Kirigami.Units.gridUnit * 22

    function cyclePage() {
        root.page = (root.page + 1) % root.digitPages.length;
    }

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
        // Empty again: leave edit mode
        if (root.entry.length === 0) {
            root.stopEditing();
        }
    }

    function stopEditing() {
        root.editing = false;
        root.entry = "";
        root.page = 0;
    }

    function submit() {
        if (root.entry.length < 4) {
            root.message = i18n("PIN must be at least 4 digits");
            return;
        }
        // Verify current PIN first, then request the new one
        if (!root.verified) {
            if (kcm.verifyPin(root.entry)) {
                root.verified = true;
                root.entry = "";
                root.message = i18n("Now enter the new PIN");
            } else {
                root.message = i18n("Incorrect PIN");
                root.entry = "";
            }
            return;
        }
        root.message = i18n("Authorizing…");
        const result = kcm.installPin(root.entry);
        if (result === "ok") {
            root.message = i18n("PIN updated (admin authorized)");
            root.hasPin = true;
            root.stopEditing();
            root.verified = false;
        } else {
            root.message = i18n("Could not save PIN: %1", result.replace("error:", ""));
            root.entry = "";
        }
    }

    property bool verified: false

    contentItem: ColumnLayout {
        spacing: Kirigami.Units.largeSpacing
        Kirigami.Heading {
            level: 3
            Layout.fillWidth: true
            text: root.hasPin ? i18n("Parental controls active") : i18n("No PIN is set")
        }

        QQC2.Label {
            Layout.fillWidth: true
            wrapMode: Text.WordWrap
            text: root.hasPin
                ? i18n("Locked apps ask for your PIN. Changing or removing the lock requires the PIN; setting a new PIN additionally requires admin authorization.")
                : i18n("Set a PIN to enable app locking from the home screen.")
        }

        QQC2.Button {
            id: changeButton
            text: root.hasPin ? i18n("Change PIN") : i18n("Set PIN")
            Layout.alignment: Qt.AlignHCenter
            onPressed: {
                root.editing = true;
                root.verified = false;
                root.entry = "";
                root.page = 0;
                root.message = "";
                pad.focus = true;
            }
        }

        QQC2.Label {
            visible: root.message.length > 0
            Layout.fillWidth: true
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
            text: root.message
        }

        // Directional pad (visible while editing)
        Item {
            id: pad
            visible: root.editing
            Layout.alignment: Qt.AlignHCenter
            implicitWidth: Kirigami.Units.gridUnit * 13
            implicitHeight: Kirigami.Units.gridUnit * 13
            focus: visible

            Keys.onPressed: (event) => {
                const ch = event.text;
                if (ch >= "0" && ch <= "9") { root.pressDigit(ch); event.accepted = true; return; }
                if (event.key === Qt.Key_Escape || event.key === Qt.Key_Back || event.key === Qt.Key_Backspace) {
                    root.backspace();
                    event.accepted = true;
                    return;
                }
                if (event.key === Qt.Key_Menu) { root.cyclePage(); event.accepted = true; return; }
                const p = root.digitPages[root.page] ?? [];
                if (event.key === Qt.Key_Up && p[0]) { root.pressDigit(p[0]); event.accepted = true; }
                else if (event.key === Qt.Key_Right && p[1]) { root.pressDigit(p[1]); event.accepted = true; }
                else if (event.key === Qt.Key_Down && p[2]) { root.pressDigit(p[2]); event.accepted = true; }
                else if (event.key === Qt.Key_Left && p[3]) { root.pressDigit(p[3]); event.accepted = true; }
                else if (event.key === Qt.Key_Return || event.key === Qt.Key_Enter || event.key === Qt.Key_Space) {
                    root.submit();
                    event.accepted = true;
                }
            }

            // Masked entry
            QQC2.Label {
                id: dots
                anchors.top: parent.top
                anchors.horizontalCenter: parent.horizontalCenter
                color: Kirigami.Theme.textColor
                text: root.entry.length > 0
                    ? Array.from({length: root.entry.length}, () => "\u25CF").join("")
                    : root.verified ? i18n("new PIN") : i18n("PIN")
            }

            // Ring
            readonly property real radius: parent.height * 0.28

            Repeater {
                // up, right, down, left, center(submit)
                model: [
                    { label: (root.digitPages[root.page] ?? [])[0] ?? "", x: 0.5, y: 0.10, submit: false },
                    { label: (root.digitPages[root.page] ?? [])[1] ?? "", x: 0.85, y: 0.5, submit: false },
                    { label: (root.digitPages[root.page] ?? [])[2] ?? "", x: 0.5, y: 0.9, submit: false },
                    { label: (root.digitPages[root.page] ?? [])[3] ?? "", x: 0.15, y: 0.5, submit: false },
                    { label: "\u2713", x: 0.5, y: 0.5, submit: true }
                ]
                delegate: QQC2.Button {
                    required property var modelData
                    anchors.centerIn: undefined
                    x: parent.width * modelData.x - width / 2
                    y: parent.height * modelData.y - height / 2
                    width: Kirigami.Units.gridUnit * 3
                    height: width
                    checkable: false
                    text: modelData.label
                    onClicked: modelData.submit ? root.submit() : root.pressDigit(modelData.label === "\u2713" ? "" : modelData.label)
                    QQC2.ToolTip.visible: false
                }
            }

            QQC2.Label {
                anchors.bottom: parent.bottom
                anchors.horizontalCenter: parent.horizontalCenter
                color: Kirigami.Theme.highlightColor
                font.bold: true
                text: {
                    const p = root.digitPages[root.page];
                    if (root.page === 0) return i18n("1–4");
                    if (root.page === 1) return i18n("5–8");
                    return i18n("9 · 0");
                }
            }
        }
    }
}
