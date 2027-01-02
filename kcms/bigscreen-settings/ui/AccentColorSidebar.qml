// SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as QQC2

import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen

Bigscreen.SidebarOverlay {
    id: root

    property string currentColor
    property bool editingCustom: false
    property int customHue: 200
    property int customSaturation: 64
    property int customBrightness: 91

    readonly property color customColor: Qt.hsva(root.customHue / 360.0,
        root.customSaturation / 100.0,
        root.customBrightness / 100.0, 1.0)
    readonly property color currentAccentColor: root.currentColor.length > 0 ? root.currentColor : "#3daee9"

    readonly property var presetOptions: [
        { name: i18n("Color scheme default"), color: "" },
        { name: i18n("Blue"), color: "#3daee9" },
        { name: i18n("Cyan"), color: "#1cdc9a" },
        { name: i18n("Green"), color: "#27ae60" },
        { name: i18n("Teal"), color: "#16a085" },
        { name: i18n("Yellow"), color: "#f1c40f" },
        { name: i18n("Orange"), color: "#f67400" },
        { name: i18n("Red"), color: "#da4453" },
        { name: i18n("Pink"), color: "#e93cac" },
        { name: i18n("Purple"), color: "#8e44ad" },
    ]

    readonly property var accentOptions: {
        const options = [{ name: i18n("Custom color"), custom: true, color: root.customColor.toString() }];
        for (let i = 0; i < root.presetOptions.length; ++i) {
            options.push(root.presetOptions[i]);
        }
        return options;
    }

    readonly property bool customSelected: {
        if (root.currentColor.length === 0) {
            return false;
        }
        const current = root.currentColor.toLowerCase();
        for (let i = 0; i < root.presetOptions.length; ++i) {
            if (root.presetOptions[i].color.toLowerCase() === current) {
                return false;
            }
        }
        return true;
    }

    function syncSelection() {
        if (root.editingCustom) {
            return;
        }
        if (root.customSelected) {
            accentView.currentIndex = 0;
            return;
        }
        const current = root.currentColor.toLowerCase();
        for (let i = 1; i < root.accentOptions.length; ++i) {
            if (root.accentOptions[i].color.toLowerCase() === current) {
                accentView.currentIndex = i;
                return;
            }
        }
        accentView.currentIndex = 1;
    }

    function openCustom() {
        const startColor = root.currentAccentColor;
        const startHue = startColor.hsvHue;
        root.customHue = isNaN(startHue) ? 0 : Math.max(0, Math.min(359, Math.round(startHue * 360)));
        root.customSaturation = Math.max(0, Math.min(100, Math.round(startColor.hsvSaturation * 100)));
        root.customBrightness = Math.max(0, Math.min(100, Math.round(startColor.hsvValue * 100)));
        root.editingCustom = true;
        Qt.callLater(function() {
            hueRow.forceActiveFocus();
        });
    }

    function returnToPresets() {
        root.editingCustom = false;
        Qt.callLater(function() {
            accentView.currentIndex = 0;
            accentView.forceActiveFocus();
        });
    }

    function applyCustom() {
        kcm.setAccentColor(root.customColor.toString());
        root.returnToPresets();
    }

    openFocusItem: accentView

    function scrollAccents(angleY, pixelY) {
        if (root.editingCustom) {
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
        accentView.wheelAccumulator += units;
        while (Math.abs(accentView.wheelAccumulator) >= 1.0) {
            const step = accentView.wheelAccumulator > 0 ? 1 : -1;
            accentView.wheelAccumulator -= step;
            const target = Math.max(0, Math.min(accentView.count - 1, accentView.currentIndex + step));
            if (target < 0 || target >= accentView.count) {
                accentView.wheelAccumulator = 0;
                break;
            }
            accentView.currentIndex = target;
            accentView.positionViewAtIndex(target, ListView.Contain);
        }
        if (!accentView.activeFocus) {
            accentView.forceActiveFocus();
        }
    }

    Connections {
        target: root
        function onOpened() {
            root.syncSelection();
        }
        function onClosed() {
            root.editingCustom = false;
        }
    }

    header: Bigscreen.SidebarOverlayHeader {
        iconSource: "preferences-desktop-color"
        title: root.editingCustom ? i18n("Custom accent color") : i18n("Accent color")
    }

    content: ColumnLayout {
        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

            ListView {
                id: accentView
                property bool customWheelScroll: true
                property real wheelAccumulator: 0
                anchors.fill: parent
                visible: !root.editingCustom
                clip: true
                spacing: Kirigami.Units.smallSpacing
                model: root.accentOptions
                focus: true
                keyNavigationEnabled: true
                highlightMoveDuration: 0

                Keys.onLeftPressed: root.close()

                WheelHandler {
                    blocking: true
                    onWheel: function(event) {
                        root.scrollAccents(event.angleDelta.y, event.pixelDelta.y);
                        event.accepted = true;
                    }
                }

                delegate: Bigscreen.ButtonDelegate {
                    id: accentDelegate
                    width: ListView.view.width - ListView.view.leftMargin - ListView.view.rightMargin

                    readonly property bool selected: modelData.custom
                        ? root.customSelected
                        : root.currentColor.toLowerCase() === modelData.color.toLowerCase()
                    readonly property color swatchColor: modelData.custom ? root.customColor : modelData.color

                    text: modelData.name
                    description: modelData.custom
                        ? (root.customSelected ? i18n("Custom accent color") : i18n("Pick any custom color"))
                        : (modelData.color === "" ? i18n("Follow the selected color scheme") : modelData.color)

                    leading: Item {
                        implicitWidth: Kirigami.Units.iconSizes.medium
                        implicitHeight: Kirigami.Units.iconSizes.medium

                        Rectangle {
                            anchors.centerIn: parent
                            width: parent.width * 0.8
                            height: width
                            radius: width / 2
                            color: modelData.custom || modelData.color !== "" ? accentDelegate.swatchColor : "transparent"
                            border.width: 2
                            border.color: modelData.custom || modelData.color !== "" ? Kirigami.Theme.highlightColor : Kirigami.Theme.disabledTextColor

                            Kirigami.Icon {
                                anchors.centerIn: parent
                                width: parent.width * 0.55
                                height: width
                                source: modelData.custom ? "color-picker" : "preferences-desktop-color"
                                visible: modelData.custom || modelData.color === ""
                            }
                        }
                    }

                    trailing: Kirigami.Icon {
                        implicitWidth: Kirigami.Units.iconSizes.smallMedium
                        implicitHeight: implicitWidth
                        source: "dialog-positive"
                        visible: accentDelegate.selected
                    }

                    onClicked: {
                        if (modelData.custom) {
                            root.openCustom();
                        } else {
                            kcm.setAccentColor(modelData.color);
                        }
                    }
                }
            }

            ColumnLayout {
                id: customView
                anchors.fill: parent
                visible: root.editingCustom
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
                                text: i18n("Custom color preview")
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
                                    text: i18n("Accent preview")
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
                    KeyNavigation.down: backButton
                    KeyNavigation.up: brightnessRow
                    onClicked: root.applyCustom()
                }

                Bigscreen.ButtonDelegate {
                    id: backButton
                    Layout.fillWidth: true
                    icon.name: "go-previous"
                    text: i18n("Back to presets")
                    KeyNavigation.down: hueRow
                    KeyNavigation.up: applyButton
                    onClicked: root.returnToPresets()
                }
            }
        }
    }
}
