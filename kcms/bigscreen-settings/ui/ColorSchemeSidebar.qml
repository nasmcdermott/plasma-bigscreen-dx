/*
    SPDX-FileCopyrightText: 2019 Aditya Mehra <aix.m@outlook.com>
    SPDX-FileCopyrightText: 2025 Devin Lin <devin@kde.org>

    SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

import QtQuick
import QtQuick.Layouts
import QtQuick.Window
import QtQuick.Controls as QQC2

import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen


Bigscreen.SidebarOverlay {
    id: root
    openFocusItem: colorSchemeView

    function scrollSchemes(angleY, pixelY) {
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
        colorSchemeView.wheelAccumulator += units;
        while (Math.abs(colorSchemeView.wheelAccumulator) >= 1.0) {
            const step = colorSchemeView.wheelAccumulator > 0 ? 1 : -1;
            colorSchemeView.wheelAccumulator -= step;
            const target = Math.max(0, Math.min(colorSchemeView.count - 1, colorSchemeView.currentIndex + step));
            if (target < 0 || target >= colorSchemeView.count) {
                colorSchemeView.wheelAccumulator = 0;
                break;
            }
            colorSchemeView.currentIndex = target;
            colorSchemeView.positionViewAtIndex(target, GridView.Contain);
        }
        if (!colorSchemeView.activeFocus) {
            colorSchemeView.forceActiveFocus();
        }
    }

    header: Bigscreen.SidebarOverlayHeader {
        iconSource: 'preferences-desktop-color'
        title: i18n("Color scheme")
    }

    content: ColumnLayout {

        GridView {
            id: colorSchemeView
            property bool customWheelScroll: true
            property real wheelAccumulator: 0
            Layout.fillWidth: true
            Layout.fillHeight: true

            Keys.onLeftPressed: root.close()

            WheelHandler {
                blocking: true
                onWheel: function(event) {
                    root.scrollSchemes(event.angleDelta.y, event.pixelDelta.y);
                    event.accepted = true;
                }
            }

            clip: true
            model: kcm.colorSchemeListModel
            cacheBuffer: parent.width * 2

            cellWidth: width
            cellHeight: Kirigami.Units.gridUnit * 8

            delegate: Bigscreen.ButtonDelegate {
                id: delegate
                width: colorSchemeView.cellWidth
                height: colorSchemeView.cellHeight

                onClicked: kcm.colorSchemeListModel.setColorScheme(model.schemeNameRole)

                contentItem: Item {
                    id: colorSchemeItemLayout
                    property var swatchColors: [
                        model.windowColorRole,
                        model.textColorRole,
                        model.buttonColorRole,
                        model.highlightColorRole,
                        model.highlightedTextColorRole
                    ]

                    Rectangle {
                        id: preview
                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.top: parent.top
                        anchors.bottom: parent.bottom
                        anchors.margins: Kirigami.Units.smallSpacing
                        color: model.windowColorRole
                        radius: Kirigami.Units.cornerRadius

                        Rectangle {
                            anchors.top: parent.top
                            anchors.left: parent.left
                            anchors.right: parent.right
                            height: Kirigami.Units.gridUnit * 3
                            color: model.activeTitleBarBackgroundRole
                            opacity: 0.95

                            QQC2.Label {
                                id: nameLabel
                                anchors.fill: parent
                                visible: text.length > 0
                                elide: Text.ElideRight
                                wrapMode: Text.WordWrap
                                maximumLineCount: 2
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                                color: model.activeTitleBarForegroundRole
                                text: model.packageNameRole
                                font.pixelSize: height * 0.4
                            }
                        }

                        RowLayout {
                            anchors.left: parent.left
                            anchors.right: parent.right
                            anchors.bottom: parent.bottom
                            anchors.margins: Kirigami.Units.gridUnit
                            spacing: Kirigami.Units.smallSpacing

                            Repeater {
                                model: colorSchemeItemLayout.swatchColors

                                Rectangle {
                                    Layout.fillWidth: true
                                    Layout.preferredHeight: Kirigami.Units.gridUnit
                                    color: modelData
                                    border.width: 1
                                    border.color: Qt.rgba(0, 0, 0, 0.25)
                                }
                            }
                        }
                    }

                    Kirigami.Icon {
                        id: dIcon
                        anchors.bottom: parent.bottom
                        anchors.bottomMargin: -Kirigami.Units.smallSpacing
                        anchors.right: parent.right
                        anchors.rightMargin: -Kirigami.Units.smallSpacing
                        width: Kirigami.Units.iconSizes.smallMedium
                        height: width
                        source: 'dialog-positive'
                        color: delegate.focusBackgroundActive ? delegate.focusContentColor : Kirigami.Theme.textColor
                        isMask: delegate.focusBrightAccent && Bigscreen.IconUtils.isMonochrome("dialog-positive")
                        visible: kcm.colorSchemeName === model.schemeNameRole
                    }
                }
            }
        }
    }
}
