// SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as QQC2

import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen

QQC2.Control {
    id: root

    property string label
    property string valueText
    property real value: 0
    property real from: 0
    property real to: 100
    property real stepSize: 5
    property bool rainbowTrack: false
    property color trackStartColor: "transparent"
    property color trackEndColor: Kirigami.Theme.highlightColor

    signal stepRequested(real delta)

    focus: true
    hoverEnabled: true
    implicitHeight: Kirigami.Units.gridUnit * 3.4
    leftPadding: Kirigami.Units.gridUnit
    rightPadding: Kirigami.Units.gridUnit

    background: Bigscreen.DelegateBackground {
        id: channelBackground
        control: root
        radius: Kirigami.Units.cornerRadius
    }

    readonly property bool focusBackgroundActive: channelBackground.hasAccentBackground
    readonly property color focusContentColor: channelBackground.contentColor
    readonly property color focusSecondaryContentColor: channelBackground.secondaryContentColor

    Keys.onLeftPressed: (event) => {
        root.stepRequested(-root.stepSize);
        event.accepted = true;
    }
    Keys.onRightPressed: (event) => {
        root.stepRequested(root.stepSize);
        event.accepted = true;
    }

    contentItem: RowLayout {
        spacing: Kirigami.Units.gridUnit

        QQC2.Label {
            Layout.preferredWidth: Kirigami.Units.gridUnit * 6
            text: root.label
            color: root.focusBackgroundActive ? root.focusContentColor : Kirigami.Theme.textColor
            font.pixelSize: Bigscreen.Units.defaultFontPixelSize
            elide: Text.ElideRight
        }

        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

            Rectangle {
                id: track
                anchors.verticalCenter: parent.verticalCenter
                width: parent.width - knob.width
                height: Kirigami.Units.gridUnit * 0.55
                radius: height / 2
                clip: true
                visible: !root.rainbowTrack
                color: root.trackEndColor

                Rectangle {
                    anchors.fill: parent
                    gradient: Gradient {
                        orientation: Gradient.Horizontal
                        GradientStop { position: 0.0; color: root.trackStartColor }
                        GradientStop { position: 1.0; color: root.trackEndColor }
                    }
                }
            }

            Rectangle {
                id: rainbowTrackItem
                anchors.verticalCenter: parent.verticalCenter
                width: parent.width - knob.width
                height: Kirigami.Units.gridUnit * 0.55
                radius: height / 2
                clip: true
                visible: root.rainbowTrack
                color: "transparent"

                Row {
                    anchors.fill: parent
                    Repeater {
                        model: 18
                        Rectangle {
                            width: rainbowTrackItem.width / 18
                            height: rainbowTrackItem.height
                            color: Qt.hsva(index / 18.0, 1.0, 1.0, 1.0)
                        }
                    }
                }
            }

            Rectangle {
                id: knob
                width: Kirigami.Units.gridUnit * 1.15
                height: width
                radius: width / 2
                anchors.verticalCenter: parent.verticalCenter
                x: {
                    if (root.to <= root.from) {
                        return 0;
                    }
                    const ratio = Math.max(0, Math.min(1, (root.value - root.from) / (root.to - root.from)));
                    return ratio * Math.max(0, parent.width - width);
                }
                color: root.focusBackgroundActive ? root.focusContentColor : "white"
                border.width: root.activeFocus ? 3 : 1
                border.color: root.activeFocus ? Kirigami.Theme.highlightColor : Qt.rgba(0, 0, 0, 0.45)
            }
        }

        QQC2.Label {
            Layout.preferredWidth: Kirigami.Units.gridUnit * 3
            horizontalAlignment: Text.AlignRight
            text: root.valueText
            color: root.focusBackgroundActive ? root.focusContentColor : Kirigami.Theme.textColor
            font.pixelSize: Bigscreen.Units.defaultFontPixelSize
        }
    }
}
