/*
    SPDX-FileCopyrightText: 2016 Marco Martin <mart@kde.org>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

import QtQuick
import QtQuick.Layouts

import org.kde.kirigami as Kirigami

import org.kde.breeze.components
import "timer.js" as AutoTriggerTimer

ActionButton {
    // otherwise the Button color group is used
    // and text legibility is broken with light themes
    // which set their own color scheme
    Kirigami.Theme.inherit: false
    Kirigami.Theme.colorSet: Kirigami.Theme.Complementary

    Layout.alignment: Qt.AlignTop

    // Optional visual scale for glyphs that fill more of their viewBox than
    // the other action icons. The layout slot stays the standard icon size so
    // the label and focus circle still line up with the other buttons.
    property real iconScale: 1.0

    icon.width: Kirigami.Units.iconSizes.huge
    icon.height: Kirigami.Units.iconSizes.huge

    property real focusScale: activeFocus || hovered ? 1.16 : 1.0

    Component.onCompleted: {
        if (background) {
            background.scale = Qt.binding(() => focusScale);
        }
        const iconItem = contentItem.children[0];
        if (iconItem) {
            iconItem.scale = Qt.binding(() => iconScale * focusScale);
        }
    }

    font.underline: false // See https://phabricator.kde.org/D9452
    opacity: activeFocus || hovered ? 1 : 0.75

    // Zoom the focused power action like Bigscreen's other controls so the
    // remote's focus is obvious without relying on the pointer. Only zoom the
    // icon and focus circle so labels keep their size and alignment.
    z: activeFocus || hovered ? 2 : 0
    Behavior on focusScale {
        NumberAnimation {
            duration: Kirigami.Units.shortDuration
            easing.type: Easing.OutCubic
        }
    }

    Keys.onPressed: {
        AutoTriggerTimer.cancelAutoTrigger();
    }
}
