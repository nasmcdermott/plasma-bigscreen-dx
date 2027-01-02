// SPDX-FileCopyrightText: 2026 Bigscreen DX Agent <agent@plasma-bigscreen-dx.local>
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Controls as QQC2

import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen
import org.kde.bigscreen.shell as BigscreenShell

// Shared label for a row of icon-only controls.
//
// The label waits a couple of seconds before appearing on the first focused
// icon, then persists while focus moves between icons in the same group until
// focus leaves the group. Enter and exit both animate opacity equally.
QQC2.ToolTip {
    id: root

    property Item anchorItem: null
    property string label: ""
    property Item focusedItem: null
    property bool revealed: false
    readonly property bool active: revealed && focusedItem !== null && label !== ""

    parent: anchorItem ? anchorItem.parent : null
    readonly property real tipWidth: width > 0 ? width : implicitWidth
    x: anchorItem ? Math.round(anchorItem.x + (anchorItem.width - tipWidth) / 2) : 0
    y: anchorItem ? Math.round(anchorItem.y + anchorItem.height + Kirigami.Units.smallSpacing) : 0

    visible: active || opacity > 0
    opacity: active ? 1 : 0
    Behavior on opacity {
        enabled: !BigscreenShell.Settings.reduceMotion
        NumberAnimation {
            duration: Kirigami.Units.longDuration
            easing.type: Easing.OutCubic
        }
    }

    text: label
    timeout: 2147483647
    padding: 0
    closePolicy: QQC2.Popup.NoAutoClose
    background: Item {}

    onOpacityChanged: {
        if (opacity === 0 && !active && focusedItem === null) {
            root.label = "";
            root.anchorItem = null;
        }
    }

    Timer {
        id: revealTimer
        interval: 2000
        repeat: false
        onTriggered: root.revealed = true
    }

    function focusIndicator(item, text) {
        if (!item) {
            return;
        }
        const nextText = text || "";
        if (root.focusedItem === item && root.label === nextText) {
            return;
        }
        root.focusedItem = item;
        root.anchorItem = item;
        root.label = nextText;
        if (nextText === "") {
            root.revealed = false;
            revealTimer.stop();
            return;
        }
        if (!root.revealed) {
            revealTimer.restart();
        }
    }

    function blurIndicator(item) {
        if (root.focusedItem !== item) {
            return;
        }
        revealTimer.stop();
        // Focus may be moving to another icon in the same group. Defer the
        // leave decision until the focus move settles so the label persists.
        Qt.callLater(function() {
            if (root.focusedItem === item) {
                const wasRevealed = root.revealed;
                root.revealed = false;
                root.focusedItem = null;
                if (!wasRevealed) {
                    root.label = "";
                    root.anchorItem = null;
                }
            }
        });
    }

    contentItem: QQC2.Label {
        text: root.text
        color: "white"
        font.pixelSize: Bigscreen.Units.defaultFontPixelSize
        font.weight: Font.Medium
        style: Text.Outline
        styleColor: "black"
    }
}
