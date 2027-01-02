// SPDX-FileCopyrightText: 2025 Devin Lin <devin@kde.org>
// SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as QQC2
import QtQuick.Templates as T
import QtQuick.Effects

import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen
import org.kde.bigscreen.ui as BigscreenUI
import org.kde.bigscreen.shell as BigscreenShell

T.Button {
    id: root

    hoverEnabled: true

    Kirigami.Theme.colorSet: Kirigami.Theme.Button
    Kirigami.Theme.inherit: false

    implicitWidth: Math.max((text && display !== T.AbstractButton.IconOnly ?
        implicitBackgroundWidth : implicitHeight) + leftInset + rightInset,
        implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset,
                             implicitContentHeight + topPadding + bottomPadding)

    Kirigami.MnemonicData.enabled: enabled && visible
    Kirigami.MnemonicData.controlType: Kirigami.MnemonicData.ActionElement
    Kirigami.MnemonicData.label: display !== T.AbstractButton.IconOnly ? text : ""
    Kirigami.MnemonicData.onActiveChanged: {
        if (background) {
            background.updateItem();
        }
    }

    /*!
       \brief Optional label shown as borderless tooltip while this button has focus.
       Used for icon-only controls so their name is still visible when focused.
     */
    property string focusLabel: ""

    icon.width: Kirigami.Units.iconSizes.medium
    icon.height: Kirigami.Units.iconSizes.medium

    topPadding: Kirigami.Units.largeSpacing // Units.verticalPadding
    bottomPadding: Kirigami.Units.largeSpacing // Units.verticalPadding
    leftPadding: Units.horizontalPadding
    rightPadding: Units.horizontalPadding

    background: DelegateBackground {
        id: delegateBackground
        control: root
        raisedBackground: !root.flat
        translucentHighlight: root.flat
    }

    readonly property bool focusBackgroundActive: delegateBackground.hasAccentBackground
    readonly property bool focusBrightAccent: delegateBackground.brightAccent && delegateBackground.hasAccentBackground
    readonly property color focusContentColor: delegateBackground.contentColor
    readonly property color focusSecondaryContentColor: delegateBackground.secondaryContentColor

    onPressed: root.forceActiveFocus()
    BigscreenUI.EnterKeyHandler.enabled: true

    function findIconTextToolTip() {
        let item = root.parent;
        while (item) {
            if (item.iconTextToolTip !== undefined) {
                return item.iconTextToolTip;
            }
            item = item.parent;
        }
        return null;
    }

    onActiveFocusChanged: {
        if (activeFocus) {
            Bigscreen.NavigationSoundEffects.playMovingSound();
            Bigscreen.NavigationRumble.playNavigationRumble();
        }
        const tooltip = findIconTextToolTip();
        if (tooltip) {
            if (activeFocus) {
                tooltip.focusIndicator(root, root.focusLabel);
            } else {
                tooltip.blurIndicator(root);
            }
        }
    }
    onFocusLabelChanged: {
        if (activeFocus) {
            const tooltip = findIconTextToolTip();
            if (tooltip) {
                tooltip.focusIndicator(root, root.focusLabel);
            }
        }
    }

    contentItem: RowLayout {
        spacing: 0

        Kirigami.Icon {
            Layout.rightMargin: internalTextItem.visible ? Kirigami.Units.gridUnit : 0
            Layout.alignment: Qt.AlignVCenter

            color: root.focusBackgroundActive ? root.focusContentColor : root.icon.color
            isMask: root.focusBrightAccent && Bigscreen.IconUtils.isMonochrome(root.icon.name)
            implicitHeight: (root.icon.name !== "") ? root.icon.height : 0
            implicitWidth: (root.icon.name !== "") ? root.icon.width : 0
            source: root.icon.name
            visible: root.icon.name != ''
            scale: ((root.activeFocus || root.hovered) && BigscreenShell.Settings.focusZoomEnabled && !BigscreenShell.Settings.reduceMotion) ? 1.18 : 1.0
            Behavior on scale { NumberAnimation { duration: Kirigami.Units.shortDuration; easing.type: Easing.OutCubic } }
        }

        QQC2.Label {
            id: internalTextItem
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignVCenter
            text: root.text
            color: root.focusBackgroundActive ? root.focusContentColor : Kirigami.Theme.textColor
            font.pixelSize: Units.defaultFontPixelSize
            elide: Text.ElideRight
            visible: root.text
            transformOrigin: Item.Left
            scale: ((root.activeFocus || root.hovered) && BigscreenShell.Settings.focusZoomEnabled && !BigscreenShell.Settings.reduceMotion) ? 1.06 : 1.0
            Behavior on scale { NumberAnimation { duration: Kirigami.Units.shortDuration; easing.type: Easing.OutCubic } }
        }
    }
}
