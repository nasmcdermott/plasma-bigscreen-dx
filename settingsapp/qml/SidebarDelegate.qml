// SPDX-FileCopyrightText: 2019 Marco Martin <mart@kde.org>
// SPDX-FileCopyrightText: 2019 Aditya Mehra <aix.m@outlook.com>
// SPDX-FileCopyrightText: 2025 Devin Lin <devin@kde.org>
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Layouts
import QtQuick.Window
import QtQuick.Controls as Controls

import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen
import org.kde.bigscreen.shell as BigscreenShell

Controls.Button {
    id: kcmButton
    property var modelData: typeof model !== "undefined" ? model : null

    property string name
    property string iconName
    property string subtitle: ""

    property bool selected

    width: settingsKCMMenu.width - settingsKCMMenu.leftMargin - settingsKCMMenu.rightMargin

    scale: (kcmButton.ListView.isCurrentItem && settingsKCMMenu.activeFocus && !BigscreenShell.Settings.reduceMotion) ? 1.05 : 1.0
    z: scale > 1 ? 1 : 0
    Behavior on scale {
        NumberAnimation {
            duration: Kirigami.Units.shortDuration
            easing.type: Easing.OutCubic
        }
    }

    leftPadding: Kirigami.Units.gridUnit * 2
    rightPadding: Kirigami.Units.gridUnit * 2
    topPadding: Kirigami.Units.largeSpacing
    bottomPadding: Kirigami.Units.largeSpacing

    background: Bigscreen.DelegateBackground {
        id: kcmButtonBackground
        control: kcmButton

        raisedBackground: false
        translucentHighlight: true
        highlighted: kcmButton.selected
        borderHighlighted: highlighted || (kcmButton.ListView.isCurrentItem && settingsKCMMenu.activeFocus)

        // Zoom is applied to the whole delegate (text + icon + background).
    }

    contentItem: RowLayout {
        id: kcmButtonLayout
        spacing: Kirigami.Units.gridUnit

        Kirigami.Icon {
            id: kcmButtonIcon
            source: kcmButton.iconName
            Layout.alignment: Qt.AlignLeft
            Layout.preferredHeight: Kirigami.Units.iconSizes.medium
            Layout.preferredWidth: kcmButtonIcon.height
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 0

            Kirigami.Heading {
                id: kcmButtonLabel
                text: kcmButton.name
                wrapMode: Text.Wrap
                elide: Text.ElideRight
                font.weight: Font.Medium
                Layout.fillWidth: true
            }

            Controls.Label {
                visible: kcmButton.subtitle !== ""
                text: kcmButton.subtitle
                color: Kirigami.Theme.textColor
                opacity: 0.65
                font.pixelSize: 13
                wrapMode: Text.WordWrap
                elide: Text.ElideRight
                maximumLineCount: 2
                Layout.fillWidth: true
            }
        }
    }
}
