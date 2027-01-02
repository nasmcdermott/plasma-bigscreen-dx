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

    // Mouse wheel steps the focused theme so the preview, check mark and
    // keyboard focus always stay in sync with what is visible.
    function scrollThemes(angleY, pixelY) {
        // Three entries per physical wheel notch (120 units) so long lists
        // stay quick, and a sensible height in pixels for touchpads/high-res
        // wheels (120 px = one notch equivalent).
        let units = 0;
        if (angleY !== 0) {
            units = -angleY / 120 * 3;
        } else if (pixelY !== 0) {
            units = -pixelY / 40;
        }
        if (units === 0) {
            return;
        }
        themeView.wheelAccumulator += units;
        while (Math.abs(themeView.wheelAccumulator) >= 1.0) {
            const step = themeView.wheelAccumulator > 0 ? 1 : -1;
            themeView.wheelAccumulator -= step;
            const target = Math.max(0, Math.min(themeView.count - 1, themeView.currentIndex + step));
            if (target < 0 || target >= themeView.count) {
                themeView.wheelAccumulator = 0;
                break;
            }
            themeView.currentIndex = target;
            themeView.positionViewAtIndex(target, ListView.Contain);
        }
        if (!themeView.activeFocus) {
            themeView.forceActiveFocus();
        }
    }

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
            property bool customWheelScroll: true
            property real wheelAccumulator: 0
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            spacing: Kirigami.Units.smallSpacing
            model: root.themeModel
            focus: true
            keyNavigationEnabled: true
            highlightMoveDuration: 0

            Keys.onLeftPressed: root.close()

            WheelHandler {
                blocking: true
                onWheel: function(event) {
                    root.scrollThemes(event.angleDelta.y, event.pixelDelta.y);
                    event.accepted = true;
                }
            }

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
                    color: themeDelegate.focusBackgroundActive ? themeDelegate.focusContentColor : Kirigami.Theme.textColor
                    isMask: themeDelegate.focusBrightAccent && Bigscreen.IconUtils.isMonochrome("dialog-positive")
                    visible: root.currentTheme === model.themeIdRole
                }

                onClicked: root.themeModel.setTheme(model.themeIdRole)
            }
        }
    }
}
