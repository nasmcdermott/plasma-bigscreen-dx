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
import org.kde.plasma.core as PlasmaCore
import org.kde.kquickcontrolsaddons
import org.kde.kirigami as Kirigami
import org.kde.bigscreen.shell as BigscreenShell
import org.kde.bigscreen as Bigscreen

import "launcher"

Item {
    id: root

    readonly property real leftMargin: Kirigami.Units.gridUnit * 4
    readonly property real rightMargin: leftMargin

    // Whether to blur the wallpaper background
    readonly property bool blurBackground: launcher.scrolledDown || root.Window.activeFocusItem === null
    readonly property bool darkenBackground: launcher.scrolledDown

    property real zoomScale: 1
    property var applets: []
    property int placementAppletId: -1
    property var widgetPositions: readWidgetPositions()
    property var widgetScales: readWidgetScales()

    readonly property real placementAreaBottom: Math.max(0, Math.min(
        root.height,
        launcher.mapToItem(root, 0, launcher.firstRowTop).y
    ))
    readonly property var placementBlockedAreas: {
        const areas = header.placementControlBounds.map(bounds => root.mapBounds(header, bounds));
        if (homeHero.enabled_ && homeHero.infoContentWidth > 0) {
            areas.push(root.mapBounds(homeHero, homeHero.infoBounds));
        }
        return areas;
    }

    signal widgetPlacementFinished(int appletId, real x, real y, bool commit)

    function readWidgetPositions() {
        try {
            const positions = JSON.parse(Plasmoid.configuration.widgetPositions || "{}");
            return positions && typeof positions === "object" && !Array.isArray(positions) ? positions : {};
        } catch (error) {
            return {};
        }
    }

    function readWidgetScales() {
        try {
            const scales = JSON.parse(Plasmoid.configuration.widgetScales || "{}");
            return scales && typeof scales === "object" && !Array.isArray(scales) ? scales : {};
        } catch (error) {
            return {};
        }
    }

    function widgetScaleFor(appletId) {
        const value = Number(widgetScales[String(appletId)]);
        if (!isFinite(value) || value <= 0) {
            return 1.0;
        }
        return Math.max(0.5, Math.min(2.5, value));
    }

    function mapBounds(sourceItem, bounds) {
        const topLeft = sourceItem.mapToItem(root, bounds.x, bounds.y);
        return { x: topLeft.x, y: topLeft.y, width: bounds.width, height: bounds.height };
    }

    function placementPositionAllowed(normalizedX, normalizedY, appletWidth, appletHeight) {
        const maxX = appletPlacementArea.width - appletWidth;
        const maxY = appletPlacementArea.height - appletHeight;
        if (maxX < 0 || maxY < 0 || normalizedX < 0 || normalizedX > 1 || normalizedY < 0 || normalizedY > 1) {
            return false;
        }

        const x = normalizedX * maxX;
        const y = normalizedY * maxY;
        const clearance = Kirigami.Units.smallSpacing;
        for (const area of placementBlockedAreas) {
            if (x + appletWidth <= area.x - clearance
                    || x >= area.x + area.width + clearance
                    || y + appletHeight <= area.y - clearance
                    || y >= area.y + area.height + clearance) {
                continue;
            }
            return false;
        }
        return true;
    }

    function nearestAllowedPlacementPosition(requestedX, requestedY, appletWidth, appletHeight) {
        const maxX = appletPlacementArea.width - appletWidth;
        const maxY = appletPlacementArea.height - appletHeight;
        if (maxX < 0 || maxY < 0) {
            return null;
        }

        const targetX = Math.max(0, Math.min(1, requestedX)) * maxX;
        const targetY = Math.max(0, Math.min(1, requestedY)) * maxY;
        const normalizedX = maxX > 0 ? targetX / maxX : 0;
        const normalizedY = maxY > 0 ? targetY / maxY : 0;
        if (placementPositionAllowed(normalizedX, normalizedY, appletWidth, appletHeight)) {
            return { x: normalizedX, y: normalizedY };
        }

        const step = Math.max(1, Kirigami.Units.gridUnit / 2);
        const stepsX = Math.ceil(maxX / step);
        const stepsY = Math.ceil(maxY / step);
        let bestX = -1;
        let bestY = -1;
        let bestDistance = Infinity;
        for (let yi = 0; yi <= stepsY; ++yi) {
            const y = Math.min(maxY, yi * step);
            const candidateY = maxY > 0 ? y / maxY : 0;
            for (let xi = 0; xi <= stepsX; ++xi) {
                const x = Math.min(maxX, xi * step);
                const candidateX = maxX > 0 ? x / maxX : 0;
                if (!placementPositionAllowed(candidateX, candidateY, appletWidth, appletHeight)) {
                    continue;
                }
                const distance = Math.pow(x - targetX, 2) + Math.pow(y - targetY, 2);
                if (distance < bestDistance) {
                    bestDistance = distance;
                    bestX = candidateX;
                    bestY = candidateY;
                }
            }
        }
        return bestX >= 0 ? { x: bestX, y: bestY } : null;
    }

    function appletHostForId(appletId) {
        for (let i = 0; i < appletRepeater.count; ++i) {
            const host = appletRepeater.itemAt(i);
            if (host && host.modelData.applet.id === appletId) {
                return host;
            }
        }
        return null;
    }

    function movePlacement(dx, dy) {
        if (placementAppletId < 0) {
            return;
        }
        const host = appletHostForId(placementAppletId);
        if (!host) {
            return;
        }
        const step = 0.04;
        const x = Math.max(0, Math.min(1, header.placementX + dx * step));
        const y = Math.max(0, Math.min(1, header.placementY + dy * step));
        if (placementPositionAllowed(x, y, host.width, host.height)) {
            header.placementX = x;
            header.placementY = y;
        }
    }

    function focusPlacingApplet() {
        if (placementAppletId >= 0) {
            header.beginPlacement(placementAppletId);
            const host = appletHostForId(placementAppletId);
            if (host && host.savedPosition) {
                header.placementX = host.savedPosition.x;
                header.placementY = host.savedPosition.y;
            }
            placementInput.forceActiveFocus();
        }
    }

    function finishPlacement(commit) {
        if (placementAppletId < 0) {
            return;
        }
        const appletId = placementAppletId;
        const x = header.placementX;
        const y = header.placementY;
        placementAppletId = -1;
        widgetPlacementFinished(appletId, x, y, commit);
    }

    transform: Scale {
        origin.x: root.width / 2;
        origin.y: root.height / 2;
        xScale: root.zoomScale
        yScale: root.zoomScale
    }

    states: [
        State {
            name: "focused"
            when: root.Window.activeFocusItem !== null

            PropertyChanges {
                target: root
                opacity: 1
                zoomScale: 1
            }
            StateChangeScript {
                script: {
                    if (root.placementAppletId >= 0) {
                        placementInput.forceActiveFocus();
                    } else {
                        launcher.forceActiveFocus();
                    }
                }
            }
        },
        State {
            name: "unfocused"
            when: root.Window.activeFocusItem === null

            PropertyChanges {
                target: root
                opacity: 0
                zoomScale: 1.1
            }
            StateChangeScript {
                // HACK: Kill xwaylandvideobridge if running - it interferes with bigscreen's focus
                script: Plasmoid.executeCommand("pkill -f xwaylandvideobridge")
            }
        }
    ]

    transitions: [
        Transition {
            to: "focused"
            ParallelAnimation {
                OpacityAnimator { duration: 300 }
                NumberAnimation { target: root; property: 'zoomScale'; duration: BigscreenShell.Settings.reduceMotion ? 0 : 600; easing.type: Easing.OutExpo }
            }
        }
    ]

    // Full-screen immersive backdrop behind header and rows (media art via
    // the focused card, app art via SteamGridDB)
    HomeHero {
        id: homeHero
        anchors.fill: parent
        heroData: launcher.heroData
        // Keep the hero title/description comfortably under the clock, and
        // lift it further (6 gridUnits, double the earlier 3) when the clock
        // shrinks so multi-line synopses clear the row headings.
        titleTopMargin: Math.max(Kirigami.Units.gridUnit * 2,
            header.largeHeight - Kirigami.Units.gridUnit
            - (header.state === "shrunk" ? Kirigami.Units.gridUnit * 6 : 0))
        topBoundMargin: header.height
        rowTopMargin: header.shrunkHeight + launcher.currentRowTop
    }

    HomeHeader {
        id: header
        anchors {
            top: parent.top
            left: parent.left
            right: parent.right
            leftMargin: root.leftMargin
            rightMargin: root.rightMargin
        }

        // Short screens don't have room for the large clock above the first row
        readonly property bool forceShrunk: (root.height < Kirigami.Units.gridUnit) * 40 || (root.width < Kirigami.Units.gridUnit * 50)
        state: (launcher.scrolledDown || forceShrunk) ? "shrunk" : "large"
        currentLauncherView: launcher.currentView
        applets: root.applets
        widgetPositions: root.widgetPositions
        placementAppletId: root.placementAppletId

        KeyNavigation.down: launcher
        KeyNavigation.tab: launcher
    }

    Item {
        id: appletPlacementArea
        x: 0
        y: 0
        width: root.width
        height: root.placementAreaBottom
        clip: false
        z: 1

        Repeater {
            id: appletRepeater
            model: root.applets

            delegate: Item {
                id: appletHost
                required property var modelData
                required property int index
                readonly property Item appletItem: modelData.item
                readonly property bool isPlacementPreview: modelData.applet.id === root.placementAppletId
                readonly property real widgetScale: root.widgetScaleFor(modelData.applet.id)
                readonly property real baseWidth: preferredSize(appletItem.Layout.preferredWidth, appletItem.implicitWidth, appletItem.switchWidth, appletItem.width, Kirigami.Units.gridUnit * 12)
                readonly property real baseHeight: preferredSize(appletItem.Layout.preferredHeight, appletItem.implicitHeight, appletItem.switchHeight, appletItem.height, Kirigami.Units.gridUnit * 6)
                readonly property var requestedPosition: header.positionForApplet(modelData.applet.id, index)
                readonly property var savedPosition: {
                    // Reference the placement area directly in the binding so it
                    // re-evaluates when the home screen gets its real size.
                    const areaWidth = appletPlacementArea.width;
                    const areaHeight = appletPlacementArea.height;
                    if (areaWidth <= 0 || areaHeight <= 0) {
                        return null;
                    }
                    return root.nearestAllowedPlacementPosition(requestedPosition.x, requestedPosition.y, width, height);
                }

                function preferredSize(layoutSize, implicitSize, switchSize, actualSize, fallbackSize) {
                    if (layoutSize > 0) {
                        return layoutSize;
                    }
                    if (implicitSize > 0) {
                        return implicitSize;
                    }
                    if (switchSize > 0) {
                        return switchSize;
                    }
                    if (actualSize > 0) {
                        return actualSize;
                    }
                    return fallbackSize;
                }

                implicitWidth: baseWidth * widgetScale
                implicitHeight: baseHeight * widgetScale
                width: implicitWidth
                height: implicitHeight
                x: Math.max(0, appletPlacementArea.width - width) * (isPlacementPreview ? header.placementX : (savedPosition ? savedPosition.x : requestedPosition.x))
                y: Math.max(0, appletPlacementArea.height - height) * (isPlacementPreview ? header.placementY : (savedPosition ? savedPosition.y : requestedPosition.y))
                visible: appletItem.status !== PlasmaCore.Types.HiddenStatus
                    && appletItem.status !== PlasmaCore.Types.PassiveStatus
                    && (isPlacementPreview
                        ? root.placementPositionAllowed(header.placementX, header.placementY, width, height)
                        : savedPosition !== null)
                enabled: !isPlacementPreview
                opacity: isPlacementPreview ? 0.58 : 1
                z: isPlacementPreview ? 1 : 0

                Rectangle {
                    anchors.fill: parent
                    visible: appletHost.isPlacementPreview
                    z: 1
                    radius: Kirigami.Units.smallSpacing
                    color: Qt.rgba(1, 1, 1, 0.12)
                    border.width: 2
                    border.color: Kirigami.Theme.highlightColor
                }

                // Layout the applet at its natural size, then scale it around
                // its center to fill the scaled host footprint. Scaling the
                // host directly would let internal layouts stretch instead of
                // scaling uniformly.
                Item {
                    id: widgetScaler
                    anchors.centerIn: parent
                    width: appletHost.baseWidth
                    height: appletHost.baseHeight
                    transform: Scale {
                        origin.x: widgetScaler.width / 2
                        origin.y: widgetScaler.height / 2
                        xScale: appletHost.widgetScale
                        yScale: appletHost.widgetScale
                    }
                }

                Component.onCompleted: {
                    appletItem.parent = widgetScaler;
                    appletItem.anchors.fill = widgetScaler;
                }

                Component.onDestruction: appletItem.parent = null

            }
        }
    }

    Item {
        id: placementInput
        anchors.fill: header
        visible: root.placementAppletId >= 0
        z: 2
        focus: visible
        activeFocusOnTab: true

    }

    Shortcut {
        sequence: "Left"
        context: Qt.WindowShortcut
        enabled: root.placementAppletId >= 0
        onActivated: root.movePlacement(-1, 0)
    }
    Shortcut {
        sequence: "Right"
        context: Qt.WindowShortcut
        enabled: root.placementAppletId >= 0
        onActivated: root.movePlacement(1, 0)
    }
    Shortcut {
        sequence: "Up"
        context: Qt.WindowShortcut
        enabled: root.placementAppletId >= 0
        onActivated: root.movePlacement(0, -1)
    }
    Shortcut {
        sequence: "Down"
        context: Qt.WindowShortcut
        enabled: root.placementAppletId >= 0
        onActivated: root.movePlacement(0, 1)
    }
    Shortcut {
        sequence: "Return"
        context: Qt.WindowShortcut
        enabled: root.placementAppletId >= 0
        onActivated: root.finishPlacement(true)
    }
    Shortcut {
        sequence: "Enter"
        context: Qt.WindowShortcut
        enabled: root.placementAppletId >= 0
        onActivated: root.finishPlacement(true)
    }
    Shortcut {
        sequence: "Space"
        context: Qt.WindowShortcut
        enabled: root.placementAppletId >= 0
        onActivated: root.finishPlacement(true)
    }
    Shortcut {
        sequence: "Escape"
        context: Qt.WindowShortcut
        enabled: root.placementAppletId >= 0
        onActivated: root.finishPlacement(false)
    }

    // Applications grid
    LauncherMenu {
        id: launcher
        enabled: root.placementAppletId < 0
        heroApi: homeHero
        anchors {
            fill: parent
            topMargin: header.shrunkHeight
        }

        leftMargin: root.leftMargin
        rightMargin: root.rightMargin
        topReservedHeight: header.height - header.shrunkHeight

        KeyNavigation.backtab: header
        KeyNavigation.up: header
    }
}
