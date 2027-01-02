/*
    SPDX-FileCopyrightText: 2013 Marco Martin <mart@kde.org>
    SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors

    SPDX-License-Identifier: GPL-2.0-or-later
*/

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as QQC2

import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen
import org.kde.bigscreen.ui as BigscreenUI

QQC2.ItemDelegate {
    id: delegate

    property bool selected: false
    property var item
    signal activated()

    Layout.fillWidth: true
    focusPolicy: Qt.StrongFocus
    hoverEnabled: true

    onPressed: delegate.forceActiveFocus()
    onClicked: delegate.activated()
    BigscreenUI.EnterKeyHandler.enabled: true

    background: Bigscreen.DelegateBackground {
        id: background
        control: delegate
        highlighted: delegate.selected || delegate.activeFocus
        translucentHighlight: true
    }

    contentItem: RowLayout {
        spacing: Kirigami.Units.gridUnit

        Kirigami.Icon {
            Layout.alignment: Qt.AlignVCenter
            implicitWidth: Kirigami.Units.iconSizes.medium
            implicitHeight: Kirigami.Units.iconSizes.medium
            source: modelData && modelData.icon ? modelData.icon : ""
            color: background.hasAccentBackground ? background.contentColor : Kirigami.Theme.textColor
            selected: background.hasAccentBackground
        }

        QQC2.Label {
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignVCenter
            text: modelData && modelData.name ? modelData.name : ""
            textFormat: Text.PlainText
            wrapMode: Text.Wrap
            color: background.hasAccentBackground ? background.contentColor : Kirigami.Theme.textColor
            font.pixelSize: Bigscreen.Units.defaultFontPixelSize
            font.bold: delegate.selected || delegate.activeFocus
        }
    }
}
