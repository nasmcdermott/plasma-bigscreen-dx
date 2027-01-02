// SPDX-FileCopyrightText: 2015 Marco Martin <mart@kde.org>
// SPDX-FileCopyrightText: 2019 Aditya Mehra <aix.m@outlook.com>
// SPDX-FileCopyrightText: 2025 Devin Lin <devin@kde.org>
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as Controls
import QtQuick.Window
import Qt5Compat.GraphicalEffects

import org.kde.plasma.plasmoid
import org.kde.kquickcontrolsaddons
import org.kde.kirigami as Kirigami
import org.kde.bigscreen.shell as BigscreenShell
import org.kde.bigscreen as Bigscreen
import org.kde.coreaddons as KCoreAddons
import org.kde.kirigamiaddons.components as KirigamiComponents

import "launcher"
import "indicators" as Indicators

Controls.Control {
    id: root

    readonly property real largeHeight: Math.min(parent.height / 2, Kirigami.Units.gridUnit * 15)
    readonly property real shrunkHeight: Kirigami.Units.gridUnit * 7

    property int currentLauncherView
    property Item downTarget
    property var applets: []
    property var widgetPositions: ({})
    property int placementAppletId: -1
    property real placementX: 0.5
    property real placementY: 0.5
    property var headerItemPositions: readHeaderItemPositions()
    property string placementHeaderTarget: ""
    property real placementHeaderOffsetX: 0
    property real placementHeaderOffsetY: 0

    function readHeaderItemPositions() {
        try {
            const positions = JSON.parse(Plasmoid.configuration.headerItemPositions || "{}");
            return positions && typeof positions === "object" && !Array.isArray(positions) ? positions : {};
        } catch (error) {
            return {};
        }
    }

    Connections {
        target: Plasmoid.configuration
        function onHeaderItemPositionsChanged() {
            root.headerItemPositions = root.readHeaderItemPositions();
        }
    }

    readonly property var effectiveItemOffsets: {
        const raw = root.headerItemPositions || ({});
        const result = {};
        for (const key of ["clock", "date", "weather"]) {
            const value = raw[key];
            if (value && typeof value === "object") {
                result[key] = {
                    x: Number.isFinite(Number(value.x)) ? Number(value.x) : 0,
                    y: Number.isFinite(Number(value.y)) ? Number(value.y) : 0
                };
            }
        }
        if (root.placementHeaderTarget !== "") {
            result[root.placementHeaderTarget] = {
                x: root.placementHeaderOffsetX,
                y: root.placementHeaderOffsetY
            };
        }
        return result;
    }

    function positionForApplet(appletId, index) {
        const saved = root.widgetPositions[String(appletId)];
        if (saved && typeof saved.x === "number" && typeof saved.y === "number") {
            return { x: Math.max(0, Math.min(1, saved.x)), y: Math.max(0, Math.min(1, saved.y)) };
        }
        const count = root.applets.length;
        return { x: count > 1 ? index / (count - 1) : 0.5, y: 0.5 };
    }

    function beginPlacement(appletId) {
        placementAppletId = appletId;
        const instance = root.applets.find(candidate => candidate.applet.id === appletId);
        if (instance) {
            const position = positionForApplet(appletId, root.applets.indexOf(instance));
            placementX = position.x;
            placementY = position.y;
        }
    }

    state: "large"
    states: [
        State {
            name: "large" // When the user is at the top of the homescreen
            PropertyChanges { target: clock; state: "column" }
            PropertyChanges { target: root; height: root.largeHeight }
            PropertyChanges {
                target: root
                topPadding: Math.min(largeHeight - clock.clockBigHeight - Kirigami.Units.gridUnit * 2, Kirigami.Units.gridUnit * 6)
            }
        },
        State {
            name: "shrunk" // When the user scrolls down in the homescreen
            PropertyChanges { target: clock; state: "row" }
            PropertyChanges { target: root; height: root.shrunkHeight }
            PropertyChanges {
                target: root
                // Same top padding as "large" (floored at 3 gridUnits), so the
                // shrunk time sits exactly where the big time sits and only
                // the font size/date change when scrolling.
                topPadding: Math.max(Kirigami.Units.gridUnit * 3, Math.min(largeHeight - clock.clockBigHeight - Kirigami.Units.gridUnit * 2, Kirigami.Units.gridUnit * 6))
            }
        }
    ]
    transitions: Transition {
        PropertyAnimation { target: root; property: 'height'; duration: BigscreenShell.Settings.reduceMotion ? 0 : 200; easing.type: Easing.InOutCubic }
        PropertyAnimation { target: root; property: 'topPadding'; duration: BigscreenShell.Settings.reduceMotion ? 0 : 200; easing.type: Easing.InOutCubic }
    }

    // Forward focus to first item
    onActiveFocusChanged: {
        if (activeFocus) {
            searchIndicator.forceActiveFocus();
        }
    }

    topPadding: 0
    bottomPadding: 0
    leftPadding: 0
    rightPadding: 0

    contentItem: RowLayout {
        id: rowLayout
        spacing: Kirigami.Units.largeSpacing

        Kirigami.Theme.inherit: false
        Kirigami.Theme.colorSet: Kirigami.Theme.Complementary

        Indicators.Clock {
            id: clock
            itemOffsets: root.effectiveItemOffsets
            Layout.alignment: Qt.AlignTop | Qt.AlignLeft
            // Offset the box by each state's font top bearing so the visible
            // clock edge sits the same distance from the top as from the side.
            Layout.topMargin: clock.state === "column"
                ? -Kirigami.Units.gridUnit * 1.3
                : -Math.round(Kirigami.Units.gridUnit * 0.94)
        }

        Item {
            Layout.fillWidth: true
        }

        RowLayout {
            id: indicatorsRow
            property var iconTextToolTip: indicatorTextToolTip
            Layout.alignment: Qt.AlignTop | Qt.AlignRight
            // Match the top border of the clock to the side border.
            Layout.topMargin: -Math.round(Kirigami.Units.gridUnit * 0.5)
            spacing: Kirigami.Units.gridUnit

            Indicators.Search {
                id: searchIndicator
                KeyNavigation.down: root.downTarget
                KeyNavigation.right: discoverIndicator
                KeyNavigation.tab: discoverIndicator
            }

            Indicators.Discover {
                id: discoverIndicator
                KeyNavigation.down: root.downTarget
                KeyNavigation.left: searchIndicator
                KeyNavigation.right: gridViewIndicator
                KeyNavigation.tab: gridViewIndicator
                KeyNavigation.backtab: searchIndicator
            }

            Indicators.GridView {
                id: gridViewIndicator
                KeyNavigation.down: root.downTarget
                currentLauncherView: root.currentLauncherView
                KeyNavigation.left: discoverIndicator
                KeyNavigation.backtab: discoverIndicator
                KeyNavigation.right: favsIndicator
                KeyNavigation.tab: favsIndicator
            }

            Indicators.Favorites {
                id: favsIndicator
                KeyNavigation.down: root.downTarget
                KeyNavigation.left: gridViewIndicator
                KeyNavigation.backtab: gridViewIndicator
                KeyNavigation.right: settingsIndicator
                KeyNavigation.tab: settingsIndicator
            }

            Indicators.Settings {
                id: settingsIndicator
                KeyNavigation.down: root.downTarget
                KeyNavigation.left: favsIndicator
                KeyNavigation.right: volumeIndicator
                KeyNavigation.tab: volumeIndicator
                KeyNavigation.backtab: favsIndicator
            }

            Indicators.Volume {
                id: volumeIndicator
                KeyNavigation.down: root.downTarget
                KeyNavigation.right: batteryIndicator
                KeyNavigation.tab: batteryIndicator
                KeyNavigation.backtab: settingsIndicator
                KeyNavigation.left: settingsIndicator
            }

            Indicators.Battery {
                id: batteryIndicator
                KeyNavigation.down: root.downTarget
                KeyNavigation.right: wifiIndicator
                KeyNavigation.tab: wifiIndicator
                KeyNavigation.backtab: volumeIndicator
                KeyNavigation.left: volumeIndicator
            }

            Indicators.Wifi {
                id: wifiIndicator
                KeyNavigation.down: root.downTarget
                KeyNavigation.right: kdeConnectIndicator
                KeyNavigation.tab: kdeConnectIndicator
                KeyNavigation.backtab: batteryIndicator
                KeyNavigation.left: batteryIndicator
            }

            Indicators.KdeConnect {
                id: kdeConnectIndicator
                KeyNavigation.down: root.downTarget
                KeyNavigation.right: shutdownIndicator
                KeyNavigation.tab: shutdownIndicator
                KeyNavigation.backtab: wifiIndicator
                KeyNavigation.left: wifiIndicator
            }

            Indicators.Shutdown {
                id: shutdownIndicator
                KeyNavigation.down: root.downTarget
                KeyNavigation.backtab: kdeConnectIndicator
                KeyNavigation.left: kdeConnectIndicator
            }
        }
    }

    IconTextToolTip {
        id: indicatorTextToolTip
    }
}
