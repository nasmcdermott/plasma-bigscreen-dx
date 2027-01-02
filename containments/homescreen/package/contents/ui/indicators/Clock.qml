// SPDX-FileCopyrightText: 2019 Nicolas Fella <nicolas.fella@gmx.de>
// SPDX-FileCopyrightText: 2020-2025 Devin Lin <devin@kde.org>
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import QtQuick.Window
import QtQml

import org.kde.kirigami as Kirigami
import org.kde.plasma.components as PC3
import org.kde.plasma.clock
import org.kde.plasma.plasmoid
import "." as Indicators

Item {
    id: root
    // clockColumn already includes the weather line, so the column height
    // accounts for it; the row state keeps the weather inline.
    implicitHeight: clockColumn.visible ? clockColumn.implicitHeight : clockRow.implicitHeight
    implicitWidth: clockColumn.visible ? clockColumn.implicitWidth : clockRow.implicitWidth

    // Per-item placement offsets (fractions of the screen width/height) for
    // the built-in clock, date and weather. Empty/zero keeps the stock layout.
    property var itemOffsets: ({})

    function itemOffset(name) {
        const offsets = root.itemOffsets || ({});
        const value = offsets[name];
        if (!value || typeof value !== "object") {
            return { x: 0, y: 0 };
        }
        return {
            x: Number.isFinite(Number(value.x)) ? Number(value.x) : 0,
            y: Number.isFinite(Number(value.y)) ? Number(value.y) : 0
        };
    }

    readonly property var clockOffset: root.itemOffset("clock")
    readonly property var dateOffset: root.itemOffset("date")
    readonly property var weatherOffset: root.itemOffset("weather")

    readonly property real offsetScreenWidth: Window.width > 0 ? Window.width : 1920
    readonly property real offsetScreenHeight: Window.height > 0 ? Window.height : 1080

    // Expose value used by the header for vertical centering. Keep this stable
    // when the clock text is hidden so the date/weather block does not jump.
    readonly property real clockBigHeight: {
        let height = columnTimeLabel.implicitHeight;
        if (root.clockShowDate) {
            height += root.clockDetailSpacing + columnDateLabel.Layout.topMargin + columnDateLabel.implicitHeight;
        }
        if (columnWeather.available) {
            height += root.clockDetailSpacing + columnWeather.implicitHeight;
        }
        return height;
    }

    // Narrow screens don't have room for the date next to the header's indicators
    readonly property bool showDateWhenShrunk: Window.width >= Kirigami.Units.gridUnit * 55

    // Clock appearance options, shared with the settings KCM through
    // Plasmoid.configuration (see config/main.xml). Defaults reproduce the
    // stock clock: 100 %, light weight, no seconds, date shown.
    // The 70-130 % range matches the clamp in setClockScale() and keeps the
    // column clock below HomeHeader.largeHeight.
    readonly property real clockScale: {
        const raw = Number(Plasmoid.configuration.clockScale);
        return Math.max(70, Math.min(130, Math.round(raw > 0 ? raw : 100))) / 100;
    }
    // Qt 6 font weights are numeric: 300 Light, 400 Normal, 500 Medium,
    // 600 DemiBold, 700 Bold, 800 ExtraBold.
    readonly property int clockWeight: {
        const configuredWeight = Number(Plasmoid.configuration.clockWeight);
        // Migrate the earlier boolean option without changing the existing look.
        const raw = configuredWeight > 0
            ? configuredWeight
            : (Plasmoid.configuration.clockBold === true ? 600 : 300);
        return Math.max(300, Math.min(800, Math.round(raw)));
    }
    // Pixels between characters, scaled with the clock size (-4 tight..8 wide).
    readonly property real clockLetterSpacing: {
        const raw = Number(Plasmoid.configuration.clockLetterSpacing);
        return Math.max(-4, Math.min(8, raw)) * root.clockScale;
    }
    // The collapsed row clock is 1.15 × 1.15 (15% up from the previous
    // 1.15 scale) larger than the historical 30 px size; the date/weather
    // detail scales with it to keep the same vertical fit.
    readonly property real rowClockScale: 1.3225
    // Keep the letter spacing proportional to the smaller collapsed time text.
    readonly property real rowClockLetterSpacing: root.clockLetterSpacing * (30 * root.rowClockScale / 72)
    readonly property bool clockShowSeconds: Plasmoid.configuration.clockShowSeconds === true
    readonly property bool clockShowClock: Plasmoid.configuration.clockShowClock !== false
    readonly property bool clockShowDate: Plasmoid.configuration.clockShowDate !== false
    readonly property real clockDetailSpacing: Math.round(Kirigami.Units.smallSpacing * root.clockScale)

    // TODO whether to show am/pm from locale?
    property var locale: Qt.locale()

    property string timeString
    property string dateString

    Clock {
        id: clock
        trackSeconds: root.clockShowSeconds
    }

    // Locale short time format, with a seconds field added when requested.
    // Reuses the locale's separator and 12/24h layout, e.g.
    // "HH:mm" -> "HH:mm:ss", "h:mm Ap" -> "h:mm:ss Ap", "H.mm" -> "H.mm.ss".
    function timeFormat() {
        const format = locale.timeFormat(Locale.ShortFormat);
        if (!root.clockShowSeconds || format.indexOf("ss") !== -1) {
            return format;
        }
        const minutes = format.match(/m{2,}/);
        if (!minutes) {
            return format;
        }
        const end = minutes.index + minutes[0].length;
        const separatorMatch = format.slice(0, minutes.index).match(/[^HhmsA-Za-z]$/);
        const separator = separatorMatch ? separatorMatch[0] : ":";
        return format.slice(0, end) + separator + "ss" + format.slice(end);
    }

    function updateClock ()
    {
        // Time only, locale-aware (24h vs am/pm, separators, etc.)
        timeString = locale.toString(
            clock.dateTime,
            timeFormat()
        )
        // Date only, long form, fully translated
        dateString = locale.toString(
            clock.dateTime,
            locale.dateFormat(Locale.LongFormat)
        )
    }

    onClockShowSecondsChanged: root.updateClock()

    Component.onCompleted: {
        updateClock(); // update right at startup
    }

    // update clock when libclock ticks
    Connections {
        target: clock
        function onDateTimeChanged() {
            updateClock();
        }
    }

    // update locale if needed
    Connections {
        target: Qt.application
        function onLocaleChanged() {
            locale = Qt.locale();
            updateClock();
        }
    }

    state: "column"
    states: [
        State {
            name: "column"
            PropertyChanges { target: clockColumn; opacity: 1 }
            PropertyChanges { target: clockRow; opacity: 0 }
        },
        State {
            name: "row"
            PropertyChanges { target: clockColumn; opacity: 0 }
            PropertyChanges { target: clockRow; opacity: 1 }
        }
    ]

    transitions: [
        Transition {
            to: "column"
            SequentialAnimation {
                PropertyAnimation { target: clockRow; property: 'opacity'; duration: 200 }
                PropertyAnimation { target: clockColumn; property: 'opacity'; duration: 200 }
            }
        },
        Transition {
            to: "row"
            SequentialAnimation {
                PropertyAnimation { target: clockColumn; property: 'opacity'; duration: 200 }
                PropertyAnimation { target: clockRow; property: 'opacity'; duration: 200 }
            }
        }
    ]

    RowLayout {
        id: clockRow
        spacing: root.clockDetailSpacing
        visible: opacity > 0

        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right

        PC3.Label {
            id: rowTimeLabel
            visible: root.clockShowClock
            color: "white"
            font.weight: root.clockWeight
            font.letterSpacing: root.rowClockLetterSpacing
            font.pixelSize: Math.round(30 * root.clockScale * root.rowClockScale)
            // Keep digits stable as the clock ticks, including with seconds enabled.
            font.features: ({ "tnum": 1 })
            Layout.alignment: Qt.AlignVCenter

            text: root.timeString
            transform: Translate {
                x: root.clockOffset.x * root.offsetScreenWidth
                y: root.clockOffset.y * root.offsetScreenHeight
            }
        }

        // Date above weather, next to the clock, both smaller and scaled
        // together so the pair fits within the clock's own height.
        Item {
            id: rowDetailHolder
            Layout.alignment: Qt.AlignVCenter
            Layout.preferredWidth: Math.ceil(rowDetailColumn.implicitWidth * rowDetailScale)
            Layout.preferredHeight: Math.ceil(rowDetailColumn.implicitHeight * rowDetailScale)

            readonly property real rowDetailScale: {
                if (!root.clockShowClock) {
                    return 1;
                }
                // Match the clock's visible glyph height (the "PM" caps), not
                // its full label box: both the clock label and the two detail
                // labels carry vertical font padding, so use 73% of the clock
                // label box height to make the stacked detail rows span
                // exactly from the top to the bottom of the clock text.
                const available = Math.max(1, rowTimeLabel.implicitHeight * 0.73);
                const natural = Math.max(1, rowDetailColumn.implicitHeight);
                // Scale proportionally with the collapsed clock so the detail
                // rows keep matching the clock caps at every collapsed size.
                return available / natural;
            }

            ColumnLayout {
                id: rowDetailColumn
                width: implicitWidth
                height: implicitHeight
                spacing: 0

                transform: Scale {
                    origin.x: 0
                    origin.y: 0
                    xScale: rowDetailHolder.rowDetailScale
                    yScale: rowDetailHolder.rowDetailScale
                }

                PC3.Label {
                    id: rowDateLabel
                    visible: root.clockShowDate && root.showDateWhenShrunk
                    color: Qt.rgba(1, 1, 1, 0.7)
                    font.pixelSize: Math.round(16 * root.clockScale)
                    text: root.dateString
                    transform: Translate {
                        x: root.dateOffset.x * root.offsetScreenWidth
                        y: root.dateOffset.y * root.offsetScreenHeight
                    }
                }

                Indicators.Weather {
                    id: rowWeather
                    visible: available
                    labelColor: Qt.rgba(1, 1, 1, 0.7)
                    textScale: root.clockScale * (13 / 22)
                    transform: Translate {
                        x: root.weatherOffset.x * root.offsetScreenWidth
                        y: root.weatherOffset.y * root.offsetScreenHeight
                    }
                }
            }
        }

        Item {
            Layout.fillWidth: true
        }
    }

    ColumnLayout {
        id: clockColumn
        spacing: root.clockDetailSpacing
        visible: opacity > 0

        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right

        PC3.Label {
            id: columnTimeLabel
            visible: root.clockShowClock
            color: "white"
            font.weight: root.clockWeight
            font.letterSpacing: root.clockLetterSpacing
            font.pixelSize: Math.round(72 * root.clockScale)
            // Tabular figures keep the clock from shifting as digits change.
            font.features: ({ "tnum": 1 })
            horizontalAlignment: Text.AlignLeft

            text: root.timeString
            transform: Translate {
                x: root.clockOffset.x * root.offsetScreenWidth
                y: root.clockOffset.y * root.offsetScreenHeight
            }
        }

        PC3.Label {
            id: columnDateLabel
            visible: root.clockShowDate
            color: "white"
            font.pixelSize: Math.round(22 * root.clockScale)
            horizontalAlignment: Text.AlignLeft

            // HACK: columnTimeLabel is of a large font size, so the internal font padding with thin
            //       letters (ex. 1) can cause this label to look misaligned (since they are both
            //       left-aligned). Adjust our left margin to account for this.
            Layout.leftMargin: columnTimeLabel.text.startsWith('1') ? Kirigami.Units.largeSpacing : 0
            // Pull the date/weather rows up snug under the expanded clock.
            Layout.topMargin: root.clockShowClock
                ? -Math.round(Kirigami.Units.gridUnit * root.clockScale)
                : 0

            text: root.dateString
            transform: Translate {
                x: root.dateOffset.x * root.offsetScreenWidth
                y: root.dateOffset.y * root.offsetScreenHeight
            }
        }

        // Weather line right under the clock (column state), aligned with
        // the date label's left edge (same margin as columnDateLabel)
        Indicators.Weather {
            id: columnWeather
            visible: available
            textScale: root.clockScale
            Layout.alignment: Qt.AlignLeft
            Layout.leftMargin: columnTimeLabel.text.startsWith('1') ? Kirigami.Units.largeSpacing : 0
            transform: Translate {
                x: root.weatherOffset.x * root.offsetScreenWidth
                y: root.weatherOffset.y * root.offsetScreenHeight
            }
        }
    }
}
