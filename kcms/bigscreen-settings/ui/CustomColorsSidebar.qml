// SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as QQC2

import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen

Bigscreen.SidebarOverlay {
    id: root

    property string editingKey: ""
    property string editingLabel: ""
    property color editStartColor: "white"
    property int customHue: 200
    property int customSaturation: 64
    property int customBrightness: 91

    readonly property color customColor: Qt.hsva(root.customHue / 360.0,
        root.customSaturation / 100.0,
        root.customBrightness / 100.0, 1.0)

    readonly property var colorEntries: [
        {
            key: "accent",
            label: i18n("Accent and focus ring"),
            description: i18n("Focus rings, selection and highlights")
        },
        {
            key: "windowBackground",
            label: i18n("Window background"),
            description: i18n("Main window and dialog background")
        },
        {
            key: "viewBackground",
            label: i18n("Content background"),
            description: i18n("Side panels, lists and views")
        },
        {
            key: "buttonBackground",
            label: i18n("Button background"),
            description: i18n("Buttons and controls")
        },
        {
            key: "text",
            label: i18n("Text"),
            description: i18n("Primary text color")
        },
        {
            key: "secondaryText",
            label: i18n("Secondary text"),
            description: i18n("Descriptions and dimmed text")
        }
    ]

    function colorForKey(key) {
        // Read the revision property so bindings re-evaluate whenever the
        // palette changes.
        void kcm.colorsRevision;
        const value = kcm.colorValue(key);
        return value.length > 0 ? value : "#3daee9";
    }

    function startEdit(entry) {
        root.editingKey = entry.key;
        root.editingLabel = entry.label;
        root.editStartColor = root.colorForKey(entry.key);
        const hue = root.editStartColor.hsvHue;
        root.customHue = isNaN(hue) ? 0 : Math.max(0, Math.min(359, Math.round(hue * 360)));
        root.customSaturation = Math.max(0, Math.min(100, Math.round(root.editStartColor.hsvSaturation * 100)));
        root.customBrightness = Math.max(0, Math.min(100, Math.round(root.editStartColor.hsvValue * 100)));
        Qt.callLater(function() {
            hueRow.forceActiveFocus();
        });
    }

    function returnToList() {
        root.editingKey = "";
        root.editingLabel = "";
        Qt.callLater(function() {
            colorView.forceActiveFocus();
        });
    }

    function applyCustom() {
        if (root.editingKey === "") {
            return;
        }
        kcm.setColorValue(root.editingKey, root.customColor.toString());
        root.returnToList();
    }

    function resetCurrent() {
        if (root.editingKey === "") {
            return;
        }
        kcm.resetColorValue(root.editingKey);
        root.returnToList();
    }

    openFocusItem: colorView

    function scrollColors(angleY, pixelY) {
        if (root.editingKey !== "") {
            return;
        }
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
        colorView.wheelAccumulator += units;
        while (Math.abs(colorView.wheelAccumulator) >= 1.0) {
            const step = colorView.wheelAccumulator > 0 ? 1 : -1;
            colorView.wheelAccumulator -= step;
            const target = Math.max(0, Math.min(colorView.count - 1, colorView.currentIndex + step));
            if (target < 0 || target >= colorView.count) {
                colorView.wheelAccumulator = 0;
                break;
            }
            colorView.currentIndex = target;
            colorView.positionViewAtIndex(target, ListView.Contain);
        }
        if (!colorView.activeFocus) {
            colorView.forceActiveFocus();
        }
    }

    Connections {
        target: root
        function onOpened() {
            root.editingKey = "";
            root.editingLabel = "";
            colorView.currentIndex = 0;
            Qt.callLater(function() {
                colorView.forceActiveFocus();
            });
        }
    }

    header: Bigscreen.SidebarOverlayHeader {
        iconSource: "preferences-desktop-color"
        title: root.editingKey === "" ? i18n("Custom colors") : root.editingLabel
    }

    content: ColumnLayout {
        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

            ListView {
                id: colorView
                property bool customWheelScroll: true
                property real wheelAccumulator: 0
                anchors.fill: parent
                visible: root.editingKey === ""
                clip: true
                spacing: Kirigami.Units.smallSpacing
                model: root.colorEntries
                focus: true
                keyNavigationEnabled: true
                highlightMoveDuration: 0

                Keys.onLeftPressed: root.close()

                WheelHandler {
                    blocking: true
                    onWheel: function(event) {
                        root.scrollColors(event.angleDelta.y, event.pixelDelta.y);
                        event.accepted = true;
                    }
                }

                delegate: Bigscreen.ButtonDelegate {
                    id: colorDelegate
                    width: ListView.view.width - ListView.view.leftMargin - ListView.view.rightMargin

                    property string currentColor: root.colorForKey(modelData.key)

                    text: modelData.label
                    description: modelData.description + " · " + currentColor.toUpperCase()

                    leading: Item {
                        implicitWidth: Kirigami.Units.iconSizes.medium
                        implicitHeight: Kirigami.Units.iconSizes.medium

                        Rectangle {
                            anchors.centerIn: parent
                            width: parent.width * 0.8
                            height: width
                            radius: width / 2
                            color: colorDelegate.currentColor
                            border.width: 2
                            border.color: Kirigami.Theme.highlightColor
                        }
                    }

                    trailing: Kirigami.Icon {
                        implicitWidth: Kirigami.Units.iconSizes.smallMedium
                        implicitHeight: implicitWidth
                        source: "go-next"
                        color: colorDelegate.focusBackgroundActive ? colorDelegate.focusContentColor : Kirigami.Theme.textColor
                        isMask: colorDelegate.focusBrightAccent && Bigscreen.IconUtils.isMonochrome("go-next")
                    }

                    onClicked: root.startEdit(modelData)
                }
            }

            ColumnLayout {
                id: editView
                anchors.fill: parent
                visible: root.editingKey !== ""
                spacing: Kirigami.Units.smallSpacing

                onVisibleChanged: {
                    if (visible) {
                        Qt.callLater(function() {
                            hueRow.forceActiveFocus();
                        });
                    }
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: Kirigami.Units.gridUnit * 6.4
                    color: Kirigami.Theme.alternateBackgroundColor
                    radius: Kirigami.Units.cornerRadius
                    border.width: 1
                    border.color: Qt.rgba(255, 255, 255, 0.08)

                    RowLayout {
                        anchors.fill: parent
                        anchors.margins: Kirigami.Units.gridUnit * 0.7
                        spacing: Kirigami.Units.gridUnit

                        Rectangle {
                            Layout.preferredWidth: Kirigami.Units.gridUnit * 4.2
                            Layout.preferredHeight: Kirigami.Units.gridUnit * 4.2
                            radius: width / 2
                            color: root.customColor
                            border.width: 2
                            border.color: Qt.rgba(255, 255, 255, 0.55)
                        }

                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: Kirigami.Units.smallSpacing

                            QQC2.Label {
                                Layout.fillWidth: true
                                text: root.editingLabel
                                color: Kirigami.Theme.textColor
                                font.pixelSize: Bigscreen.Units.defaultFontPixelSize
                            }

                            QQC2.Label {
                                Layout.fillWidth: true
                                text: root.customColor.toString().toUpperCase()
                                color: Kirigami.Theme.textColor
                                font.pixelSize: Bigscreen.Units.defaultFontPixelSize * 1.25
                                font.weight: Font.DemiBold
                            }

                            Rectangle {
                                Layout.fillWidth: true
                                Layout.preferredHeight: Kirigami.Units.gridUnit * 1.7
                                radius: Kirigami.Units.cornerRadius
                                color: "transparent"
                                border.width: 2
                                border.color: root.customColor

                                QQC2.Label {
                                    anchors.fill: parent
                                    anchors.leftMargin: Kirigami.Units.gridUnit
                                    verticalAlignment: Text.AlignVCenter
                                    text: i18n("Color preview")
                                    color: Kirigami.Theme.textColor
                                    font.pixelSize: Bigscreen.Units.defaultFontPixelSize
                                }
                            }
                        }
                    }
                }

                ColorChannelRow {
                    id: hueRow
                    Layout.fillWidth: true
                    label: i18n("Hue")
                    value: root.customHue
                    from: 0
                    to: 359
                    stepSize: 5
                    rainbowTrack: true
                    valueText: root.customHue + "°"
                    KeyNavigation.down: saturationRow
                    KeyNavigation.up: backButton
                    onStepRequested: (delta) => {
                        root.customHue = Math.max(0, Math.min(359, root.customHue + delta));
                    }
                }

                ColorChannelRow {
                    id: saturationRow
                    Layout.fillWidth: true
                    label: i18n("Saturation")
                    value: root.customSaturation
                    from: 0
                    to: 100
                    stepSize: 5
                    valueText: root.customSaturation + "%"
                    trackStartColor: Qt.hsva(root.customHue / 360.0, 0.0, root.customBrightness / 100.0, 1.0)
                    trackEndColor: Qt.hsva(root.customHue / 360.0, 1.0, root.customBrightness / 100.0, 1.0)
                    KeyNavigation.down: brightnessRow
                    KeyNavigation.up: hueRow
                    onStepRequested: (delta) => {
                        root.customSaturation = Math.max(0, Math.min(100, root.customSaturation + delta));
                    }
                }

                ColorChannelRow {
                    id: brightnessRow
                    Layout.fillWidth: true
                    label: i18n("Brightness")
                    value: root.customBrightness
                    from: 0
                    to: 100
                    stepSize: 5
                    valueText: root.customBrightness + "%"
                    trackStartColor: "black"
                    trackEndColor: Qt.hsva(root.customHue / 360.0, root.customSaturation / 100.0, 1.0, 1.0)
                    KeyNavigation.down: applyButton
                    KeyNavigation.up: saturationRow
                    onStepRequested: (delta) => {
                        root.customBrightness = Math.max(0, Math.min(100, root.customBrightness + delta));
                    }
                }

                Bigscreen.ButtonDelegate {
                    id: applyButton
                    Layout.fillWidth: true
                    icon.name: "dialog-ok-apply"
                    text: i18n("Apply color")
                    KeyNavigation.down: resetButton
                    KeyNavigation.up: brightnessRow
                    onClicked: root.applyCustom()
                }

                Bigscreen.ButtonDelegate {
                    id: resetButton
                    Layout.fillWidth: true
                    icon.name: "edit-undo"
                    text: i18n("Reset to color scheme default")
                    KeyNavigation.down: backButton
                    KeyNavigation.up: applyButton
                    onClicked: root.resetCurrent()
                }

                Bigscreen.ButtonDelegate {
                    id: backButton
                    Layout.fillWidth: true
                    icon.name: "go-previous"
                    text: i18n("Back to custom colors")
                    KeyNavigation.down: hueRow
                    KeyNavigation.up: resetButton
                    onClicked: root.returnToList()
                }
            }
        }
    }
}
