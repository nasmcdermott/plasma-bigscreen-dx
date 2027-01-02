/*
    SPDX-FileCopyrightText: 2014-2015 Harald Sitter <sitter@kde.org>
    SPDX-FileCopyrightText: 2019 Sefa Eyeoglu <contact@scrumplex.net>
    SPDX-FileCopyrightText: 2019 Aditya Mehra <aix.m@outlook.com>
    SPDX-FileCopyrightText: 2025 Devin Lin <devin@kde.org>

    SPDX-License-Identifier: GPL-2.0-only OR GPL-3.0-only OR LicenseRef-KDE-Accepted-GPL
*/

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as QQC2

import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen
import org.kde.bigscreen.shell as BigscreenShell
import org.kde.plasma.private.volume

Bigscreen.ItemDelegate {
    id: root
    property var model
    property var slider: sliderLoader.item ? sliderLoader.item.sliderObject : null

    function increaseVal() {
        if (slider) {
            var l = 0
            l = slider.position + 0.05
            slider.value = slider.valueAt(l);
        }
    }

    function decreaseVal() {
        if (slider) {
            var l = 0
            l = slider.position - 0.05
            slider.value = slider.valueAt(l);
        }
    }

    contentItem: ColumnLayout {
        spacing: Kirigami.Units.smallSpacing

        QQC2.Label {
            id: label

            visible: text.length > 0
            Layout.fillWidth: true

            wrapMode: Text.WordWrap
            maximumLineCount: 1
            font.pixelSize: Bigscreen.Units.defaultFontPixelSize
            elide: Text.ElideRight
            color: root.focusBackgroundActive ? root.focusContentColor : Kirigami.Theme.textColor
            text: i18n("Adjust Volume")
            transformOrigin: Item.Left
            scale: ((root.activeFocus || root.hovered) && BigscreenShell.Settings.focusZoomEnabled && !BigscreenShell.Settings.reduceMotion) ? 1.06 : 1.0
            Behavior on scale { NumberAnimation { duration: Kirigami.Units.shortDuration; easing.type: Easing.OutCubic } }
        }

        RowLayout {
            Layout.fillWidth: true

            Kirigami.Icon {
                Layout.alignment: Qt.AlignHCenter
                Layout.preferredHeight: Kirigami.Units.iconSizes.medium
                Layout.preferredWidth: Kirigami.Units.iconSizes.medium
                source: "audio-card"
                color: root.focusBackgroundActive ? root.focusContentColor : Kirigami.Theme.textColor
                isMask: root.focusBrightAccent && Bigscreen.IconUtils.isMonochrome("audio-card")
                scale: ((root.activeFocus || root.hovered) && BigscreenShell.Settings.focusZoomEnabled && !BigscreenShell.Settings.reduceMotion) ? 1.18 : 1.0
                Behavior on scale { NumberAnimation { duration: Kirigami.Units.shortDuration; easing.type: Easing.OutCubic } }
            }

            Loader {
                id: sliderLoader
                active: false

                Layout.alignment: Qt.AlignVCenter
                Layout.fillWidth: true

                // HACK: reload slider when model changes
                Connections {
                    target: root
                    function onModelChanged() {
                        sliderLoader.active = false;
                        if (root.model) {
                            sliderLoader.active = true;
                        }
                    }
                }

                sourceComponent: RowLayout {
                    property var sliderObject: slider

                    QQC2.Slider {
                        id: slider
                        Layout.alignment: Qt.AlignVCenter
                        Layout.fillWidth: true

                        // Helper properties to allow async slider updates.
                        // While we are sliding we must not react to value updates
                        // as otherwise we can easily end up in a loop where value
                        // changes trigger volume changes trigger value changes.
                        property int volume: model.Volume
                        property bool ignoreValueChange: true

                        from: model.PulseAudio.MinimalVolume
                        to: model.PulseAudio.NormalVolume

                        visible: model.HasVolume
                        enabled: model.VolumeWritable
                        opacity: model.Muted ? 0.5 : 1

                        Component.onCompleted: {
                            ignoreValueChange = false;
                        }

                        onVolumeChanged: {
                            var oldIgnoreValueChange = ignoreValueChange;
                            ignoreValueChange = true;
                            value = model.Volume;
                            ignoreValueChange = oldIgnoreValueChange;
                        }

                        onValueChanged: model.Volume = value;

                        onPressedChanged: {
                            if (!pressed) {
                                // Make sure to sync the volume once the button was
                                // released.
                                // Otherwise it might be that the slider is at v10
                                // whereas PA rejected the volume change and is
                                // still at v15 (e.g.).
                                updateTimer.restart();
                            }
                        }
                    }

                    QQC2.Label {
                        id: percentLabel
                        readonly property real value: (model.PulseObject.volume > slider.maximumValue) ? model.PulseObject.volume : slider.value

                        Layout.alignment: Qt.AlignVCenter
                        Layout.preferredWidth: contentWidth + Kirigami.Units.largeSpacing

                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        text: i18nc("volume percentage", "%1%", Math.round(value / model.PulseAudio.NormalVolume * 100.0))
                        color: root.focusBackgroundActive ? root.focusContentColor : Kirigami.Theme.textColor
                        font.pixelSize: Bigscreen.Units.defaultFontPixelSize
                        scale: ((root.activeFocus || root.hovered) && BigscreenShell.Settings.focusZoomEnabled && !BigscreenShell.Settings.reduceMotion) ? 1.08 : 1.0
                        Behavior on scale { NumberAnimation { duration: Kirigami.Units.shortDuration; easing.type: Easing.OutCubic } }
                    }
                }
            }
        }
    }
}
