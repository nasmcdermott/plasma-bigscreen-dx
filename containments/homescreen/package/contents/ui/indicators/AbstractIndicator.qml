/*
    SPDX-FileCopyrightText: 2019 Marco Martin <mart@kde.org>
    SPDX-FileCopyrightText: 2013-2017 Jan Grulich <jgrulich@redhat.com>
    SPDX-FileCopyrightText: 2025 Devin Lin <devin@kde.org>

    SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as QQC2

import org.kde.plasma.components as PlasmaComponents
import org.kde.bigscreen as Bigscreen
import org.kde.bigscreen.ui as BigscreenUI
import org.kde.bigscreen.shell as BigscreenShell
import org.kde.kirigami as Kirigami
import org.kde.ksvg as KSvg

PlasmaComponents.ToolButton {
    id: button

    Kirigami.Theme.inherit: false
    Kirigami.Theme.colorSet: Kirigami.Theme.Complementary

    Layout.preferredWidth: height

    // Force monochrome tinting for package-local SVGs whose mask detection
    // cannot inspect the file through the icon theme loader.
    property bool monochromeIcon: false

    hoverEnabled: true
    scale: ((activeFocus || hovered) && BigscreenShell.Settings.focusZoomEnabled && !BigscreenShell.Settings.reduceMotion) ? 1.15 : 1.0
    z: ((activeFocus || hovered) && BigscreenShell.Settings.focusZoomEnabled && !BigscreenShell.Settings.reduceMotion) ? 2 : 0
    Behavior on scale {
        NumberAnimation {
            duration: Kirigami.Units.shortDuration
            easing.type: Easing.OutCubic
        }
    }

    leftPadding: Kirigami.Units.smallSpacing
    topPadding: Kirigami.Units.smallSpacing
    rightPadding: Kirigami.Units.smallSpacing
    bottomPadding: Kirigami.Units.smallSpacing

    function findIconTextToolTip() {
        let item = button.parent;
        while (item) {
            if (item.iconTextToolTip !== undefined) {
                return item.iconTextToolTip;
            }
            item = item.parent;
        }
        return null;
    }

    onActiveFocusChanged: {
        const tooltip = findIconTextToolTip();
        if (tooltip) {
            if (activeFocus) {
                tooltip.focusIndicator(button, button.text);
            } else {
                tooltip.blurIndicator(button);
            }
        }
    }
    onTextChanged: {
        if (activeFocus) {
            const tooltip = findIconTextToolTip();
            if (tooltip) {
                tooltip.focusIndicator(button, button.text);
            }
        }
    }

    background: Bigscreen.DelegateBackground {
        id: indicatorBackground
        control: button
        raisedBackground: false
        translucentHighlight: true
    }

    contentItem: Kirigami.Icon {
        id: icon
        source: button.icon.name
        isMask: button.monochromeIcon || Bigscreen.IconUtils.isMonochrome(button.icon.name)
        color: indicatorBackground.hasAccentBackground
            ? indicatorBackground.contentColor
            : Kirigami.Theme.textColor
    }

    BigscreenUI.EnterKeyHandler.enabled: true

    onClicked: (event)=> {
        Bigscreen.NavigationSoundEffects.playClickedSound();
        Bigscreen.NavigationRumble.playNavigationRumble();
    }

    Keys.onPressed: (event)=> {
        switch (event.key) {
            case Qt.Key_Down:
            case Qt.Key_Right:
            case Qt.Key_Left:
            case Qt.Key_Tab:
            case Qt.Key_Backtab:
                Bigscreen.NavigationSoundEffects.playMovingSound();
                Bigscreen.NavigationRumble.playNavigationRumble();
                break;
            default:
                break;
        }
    }
}
