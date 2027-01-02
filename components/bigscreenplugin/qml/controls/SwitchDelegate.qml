// SPDX-FileCopyrightText: 2025 Devin Lin <devin@kde.org>
// SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL

import QtQuick
import QtQuick.Templates as T
import QtQuick.Layouts
import QtQuick.Controls as QQC2

import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen
import org.kde.bigscreen.ui as BigscreenUI
import org.kde.bigscreen.shell as BigscreenShell

T.SwitchDelegate {
    id: root

    /*!
       \brief Whether the delegate should be visually raised over the view.

       \default true
     */
    property bool raisedBackground: true

    /*!
       \brief A label containing secondary text that appears under the
       inherited text property.

       This provides additional information shown in a faint gray color.
       \default ""
     */
    property string description: ""

    /*!
       \qmlproperty Label descriptionItem
       \brief This property allows for access to the description label item.
     */
    property alias descriptionItem: internalDescriptionItem

    /*!
       \brief This property specifies whether the description font should be smaller
     */
    property bool smallDescription: true

    /*!
       \qmlproperty Label textItem
       \brief This property holds allows for access to the text label item.
     */
    property alias textItem: internalTextItem

    /*!
       \brief This property holds an item that will be displayed before
       the delegate's contents.
       \default null
     */
    property var leading: null

    /*!
       \brief This property holds the padding after the leading item.
       \default Kirigami.Units.smallSpacing
     */
    property real leadingPadding: Kirigami.Units.gridUnit

    /*!
       \brief This property holds an item that will be displayed after
       the delegate's contents.
       \default null
     */
    property var trailing: null

    /*!
       \brief This property holds the padding before the trailing item.
       \default Kirigami.Units.smallSpacing
     */
    property real trailingPadding: Kirigami.Units.gridUnit

    verticalPadding: Units.verticalPadding
    horizontalPadding: Units.horizontalPadding
    leftPadding: verticalPadding
    rightPadding: verticalPadding
    topPadding: horizontalPadding
    bottomPadding: horizontalPadding

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset,
                            implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset,
                             implicitContentHeight + topPadding + bottomPadding,
                             implicitIndicatorHeight + topPadding + bottomPadding)

    spacing: Kirigami.Units.smallSpacing

    topInset: TableView.view ? 0 : Math.ceil(Kirigami.Units.mediumSpacing / 2)
    bottomInset: TableView.view ? 0 : Math.ceil(Kirigami.Units.mediumSpacing / 2)
    leftInset: TableView.view ? 0 : Kirigami.Units.smallSpacing
    rightInset: TableView.view ? 0 : Kirigami.Units.smallSpacing

    focusPolicy: Qt.StrongFocus
    hoverEnabled: true
    background: DelegateBackground {
        id: delegateBackground
        control: root
        raisedBackground: root.raisedBackground
        alternateBackgroundColor: true
    }

    readonly property bool focusBackgroundActive: delegateBackground.hasAccentBackground
    readonly property bool focusBrightAccent: delegateBackground.brightAccent && delegateBackground.hasAccentBackground
    readonly property color focusContentColor: delegateBackground.contentColor
    readonly property color focusSecondaryContentColor: delegateBackground.secondaryContentColor
    readonly property color focusWashColor: delegateBackground.effectiveHighlightBackground

    icon {
        width: Kirigami.Units.iconSizes.medium
        height: Kirigami.Units.iconSizes.medium
    }

    Layout.fillWidth: true

    onPressed: root.forceActiveFocus()
    BigscreenUI.EnterKeyHandler.enabled: true
    onClicked: Bigscreen.NavigationRumble.playConfirmRumble()

    onActiveFocusChanged: {
        if (activeFocus) {
            Bigscreen.NavigationSoundEffects.playMovingSound();
            Bigscreen.NavigationRumble.playNavigationRumble();

        }
    }

    contentItem: RowLayout {
        spacing: 0

        QQC2.Control {
            Layout.rightMargin: visible ? root.leadingPadding : 0
            visible: root.leading
            implicitHeight: visible ? root.leading.implicitHeight : 0
            implicitWidth: visible ? root.leading.implicitWidth : 0
            contentItem: root.leading
            transformOrigin: Item.Left
            scale: ((root.activeFocus || root.hovered) && BigscreenShell.Settings.focusZoomEnabled && !BigscreenShell.Settings.reduceMotion) ? 1.08 : 1.0
            Behavior on scale { NumberAnimation { duration: Kirigami.Units.shortDuration; easing.type: Easing.OutCubic } }
        }

        Kirigami.Icon {
            Layout.rightMargin: Kirigami.Units.gridUnit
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

        ColumnLayout {
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignVCenter
            spacing: (!internalTextItem.visible || !internalDescriptionItem.visible) ? 0 : Kirigami.Units.smallSpacing

            QQC2.Label {
                id: internalTextItem
                Layout.fillWidth: true
                text: root.text
                color: root.focusBackgroundActive ? root.focusContentColor : Kirigami.Theme.textColor
                font.pixelSize: Units.defaultFontPixelSize
                elide: Text.ElideRight
                visible: root.text
                Accessible.ignored: true // base class sets this text on root already
                transformOrigin: Item.Left
                scale: ((root.activeFocus || root.hovered) && BigscreenShell.Settings.focusZoomEnabled && !BigscreenShell.Settings.reduceMotion) ? 1.06 : 1.0
                Behavior on scale { NumberAnimation { duration: Kirigami.Units.shortDuration; easing.type: Easing.OutCubic } }
            }
            QQC2.Label {
                id: internalDescriptionItem
                Layout.fillWidth: true
                text: root.description
                font.pixelSize: root.smallDescription ? 14 : Units.defaultFontPixelSize
                color: root.focusBackgroundActive ? root.focusSecondaryContentColor : Kirigami.Theme.disabledTextColor
                visible: root.description !== ''
                elide: Text.ElideRight
                wrapMode: Text.Wrap
                transformOrigin: Item.Left
                scale: ((root.activeFocus || root.hovered) && BigscreenShell.Settings.focusZoomEnabled && !BigscreenShell.Settings.reduceMotion) ? 1.06 : 1.0
                Behavior on scale { NumberAnimation { duration: Kirigami.Units.shortDuration; easing.type: Easing.OutCubic } }
            }
        }

        QQC2.Switch {
            id: switchItem
            focusPolicy: Qt.NoFocus // provided by delegate
            Layout.leftMargin: Units.horizontalSpacing
            Layout.alignment: Qt.AlignVCenter
            scale: ((root.activeFocus || root.hovered) && BigscreenShell.Settings.focusZoomEnabled && !BigscreenShell.Settings.reduceMotion) ? 1.12 : 1.0
            Behavior on scale { NumberAnimation { duration: Kirigami.Units.shortDuration; easing.type: Easing.OutCubic } }

            enabled: root.enabled
            checked: root.checked

            spacing: 0
            contentItem: null

            topPadding: 0
            leftPadding: 0
            rightPadding: 0
            bottomPadding: 0

            // Mirrors the org.kde.desktop SwitchIndicator so normal switches
            // keep the stock look, but swaps to an inverted high-contrast
            // palette while the bright-accent focus wash is active.
            indicator: Item {
                id: switchIndicator

                readonly property bool inverted: root.focusBrightAccent
                readonly property color baseBackgroundColor: switchIndicator.inverted ? "#ffffff" : Kirigami.Theme.backgroundColor
                readonly property color baseTextColor: switchIndicator.inverted ? "#000000" : Kirigami.Theme.textColor
                readonly property color accentColor: switchIndicator.inverted ? "#000000" : Kirigami.Theme.highlightColor
                readonly property color hoverColor: switchIndicator.inverted ? "#000000" : Kirigami.Theme.hoverColor

                readonly property color switchBorderColor: switchItem.checked ? switchIndicator.accentColor : switchIndicator.handleBorderColor
                readonly property color handleColor: switchIndicator.baseBackgroundColor
                readonly property color handleBorderColor: (switchItem.hovered || switchItem.visualFocus)
                    ? switchIndicator.hoverColor
                    : (switchIndicator.inverted
                        ? Qt.rgba(0, 0, 0, 0.45)
                        : Kirigami.ColorUtils.linearInterpolation(switchIndicator.baseBackgroundColor,
                                                                   switchIndicator.baseTextColor,
                                                                   Kirigami.Theme.frameContrast))

                function blendBackgroundWithTextColorWithRatio(factor: double): color {
                    return Qt.tint(switchIndicator.baseTextColor,
                                   Qt.alpha(switchIndicator.baseBackgroundColor, factor));
                }

                implicitWidth: implicitHeight * 2
                implicitHeight: Kirigami.Units.gridUnit
                x: switchItem.leftPadding + (switchItem.availableWidth - width) / 2
                y: switchItem.topPadding + Math.round((switchItem.availableHeight - height) / 2)
                layer.enabled: switchItem.opacity < 1.0

                Kirigami.Theme.colorSet: Kirigami.Theme.Button
                Kirigami.Theme.inherit: false

                Rectangle {
                    id: inactive

                    anchors {
                        fill: parent
                        topMargin: Math.floor(parent.height / 6)
                        bottomMargin: Math.floor(parent.height / 6)
                    }

                    radius: Math.round(height / 2)
                    color: switchIndicator.inverted
                        ? root.focusWashColor
                        : switchIndicator.blendBackgroundWithTextColorWithRatio(0.9)
                    border.color: switchIndicator.switchBorderColor
                }

                Rectangle {
                    anchors {
                        left: inactive.left
                        top: inactive.top
                        bottom: inactive.bottom
                        right: handle.right
                    }

                    radius: inactive.radius
                    color: switchIndicator.inverted ? "transparent" : Qt.alpha(switchIndicator.accentColor, 0.5)
                }

                Rectangle {
                    id: handle

                    x: Math.max(0, Math.min(parent.width - width, switchItem.visualPosition * parent.width - (width / 2)))

                    anchors {
                        top: parent.top
                        bottom: parent.bottom
                    }

                    width: height
                    radius: Math.floor(width / 2)
                    color: switchIndicator.handleColor
                    border.color: switchIndicator.handleBorderColor

                    Behavior on x {
                        enabled: !switchItem.pressed && Kirigami.Units.shortDuration > 0
                        SmoothedAnimation { duration: Kirigami.Units.shortDuration }
                    }
                }
            }

            onToggled: root.toggled()
            onClicked: root.clicked()
            onPressAndHold: root.pressAndHold()
            onDoubleClicked: root.doubleClicked()

            Accessible.ignored: true
        }


        QQC2.Control {
            Layout.leftMargin: visible ? root.trailingPadding : 0
            visible: root.trailing
            implicitHeight: visible ? root.trailing.implicitHeight : 0
            implicitWidth: visible ? root.trailing.implicitWidth : 0
            contentItem: root.trailing
            transformOrigin: Item.Right
            scale: ((root.activeFocus || root.hovered) && BigscreenShell.Settings.focusZoomEnabled && !BigscreenShell.Settings.reduceMotion) ? 1.08 : 1.0
            Behavior on scale { NumberAnimation { duration: Kirigami.Units.shortDuration; easing.type: Easing.OutCubic } }
        }
    }
}
