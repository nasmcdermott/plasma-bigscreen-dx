// SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as QQC2

import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen

Bigscreen.SidebarOverlay {
    id: root

    property string title
    property string iconSource
    property var themeModel
    property string currentTheme

    readonly property string previewThemeId: {
        const model = root.themeModel;
        if (!model) {
            return "";
        }
        return model.themeIdAt(themeView.currentIndex);
    }
    readonly property string previewName: {
        const model = root.themeModel;
        if (!model) {
            return "";
        }
        return model.displayNameAt(themeView.currentIndex);
    }

    openFocusItem: themeView

    Connections {
        target: root
        function onOpened() {
            if (!root.themeModel) {
                return;
            }
            const index = root.themeModel.indexOfTheme(root.currentTheme);
            if (index >= 0) {
                themeView.currentIndex = index;
            }
        }
    }

    header: Bigscreen.SidebarOverlayHeader {
        iconSource: root.iconSource
        title: root.title
        subtitle: root.previewName
    }

    content: ColumnLayout {
        spacing: Kirigami.Units.gridUnit

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: Kirigami.Units.gridUnit * 9
            color: Kirigami.Theme.alternateBackgroundColor
            radius: Kirigami.Units.cornerRadius
            border.width: 1
            border.color: Qt.rgba(255, 255, 255, 0.08)
            clip: true

            Image {
                id: previewImage
                anchors.fill: parent
                anchors.margins: Kirigami.Units.smallSpacing
                source: root.themeModel && root.previewThemeId.length > 0
                    ? root.themeModel.previewImage(root.previewThemeId)
                    : ""
                fillMode: Image.PreserveAspectFit
                asynchronous: true
                cache: true
            }

            QQC2.BusyIndicator {
                anchors.centerIn: parent
                running: previewImage.status === Image.Loading
                visible: running
            }
        }

        ListView {
            id: themeView
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            spacing: Kirigami.Units.smallSpacing
            model: root.themeModel
            focus: true
            keyNavigationEnabled: true
            highlightMoveDuration: 0

            Keys.onLeftPressed: root.close()

            delegate: Bigscreen.ButtonDelegate {
                id: themeDelegate
                width: ListView.view.width - ListView.view.leftMargin - ListView.view.rightMargin

                text: model.displayNameRole
                description: (model.themeIdRole !== model.displayNameRole) ? model.themeIdRole : ""
                icon.name: root.iconSource

                trailing: Kirigami.Icon {
                    implicitWidth: Kirigami.Units.iconSizes.smallMedium
                    implicitHeight: implicitWidth
                    source: "dialog-positive"
                    visible: root.currentTheme === model.themeIdRole
                }

                onClicked: root.themeModel.setTheme(model.themeIdRole)
            }
        }
    }
}
