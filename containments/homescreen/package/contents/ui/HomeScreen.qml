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

    // When the user opts to keep the homescreen visible in quick settings,
    // the homescreen must stay in its focused state continuously: not only
    // while the overlay is open, but also during the brief handoff before
    // focus returns to this window. Otherwise opening/closing quick settings
    // would fade the UI out to the wallpaper and replay the zoom animation.
    readonly property bool keepVisibleDuringOverlay: BigscreenShell.Settings.keepHomeScreenVisibleInQuickSettings

    // Whether the app grid is currently replacing the home rows.
    readonly property bool gridViewActive: launcher.currentView === LauncherMenu.CurrentView.Grid

    // Whether to blur the wallpaper background
    readonly property bool blurBackground: launcher.scrolledDown || gridViewActive
        || (!keepVisibleDuringOverlay && root.Window.activeFocusItem === null)
    readonly property bool darkenBackground: launcher.scrolledDown || gridViewActive

    property real zoomScale: 1
    property var applets: []
    property int placementAppletId: -1
    property var widgetPositions: readWidgetPositions()
    property var widgetScales: readWidgetScales()
    property string placementHeaderTarget: ""
    property real placementHeaderOffsetX: 0
    property real placementHeaderOffsetY: 0
    readonly property bool placementActive: root.placementAppletId >= 0 || root.placementHeaderTarget !== ""

    readonly property real placementAreaBottom: Math.max(0, Math.min(
        root.height,
        launcher.mapToItem(root, 0, launcher.firstRowTop).y
    ))

    signal widgetPlacementFinished(int appletId, real x, real y, bool commit)
    signal headerItemPlacementFinished(string target, real x, real y, bool commit)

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

    function readHeaderItemPositions() {
        try {
            const positions = JSON.parse(Plasmoid.configuration.headerItemPositions || "{}");
            return positions && typeof positions === "object" && !Array.isArray(positions) ? positions : {};
        } catch (error) {
            return {};
        }
    }

    // Whether the window's active focus item is a real, visible control that
    // still lives inside the home screen. A stale activeFocusItem can point to
    // a destroyed delegate or to a bare FocusScope vacuum after an app or a
    // shell overlay closes, which leaves every key press going nowhere.
    function hasUsableFocus() {
        const window = root.Window.window;
        const item = window ? window.activeFocusItem : null;
        if (!item) {
            return false;
        }
        if (item === root || item === launcher || item instanceof FocusScope) {
            return false;
        }
        let current = item;
        while (current) {
            if (current === root) {
                return true;
            }
            if (!current.visible || !current.enabled) {
                return false;
            }
            current = current.parent;
        }
        return false;
    }

    function ensureFocus(forceRehome) {
        if (root.placementActive) {
            if (typeof placementInput !== "undefined" && placementInput) {
                placementInput.forceActiveFocus();
            }
        } else if (typeof launcher !== "undefined" && launcher) {
            if (forceRehome || !root.hasUsableFocus()) {
                launcher.rehomeFocus();
            }
            // Otherwise keep whatever real control (header indicator, widget,
            // row delegate) currently owns focus; stealing it back to the
            // launcher here made Up/Down to the header bounce straight back.
        }
    }

    function isDescendantOfRoot(item) {
        let current = item;
        while (current) {
            if (current === root) {
                return true;
            }
            current = current.parent;
        }
        return false;
    }

    function showLauncherHome() {
        if (typeof launcher !== "undefined" && launcher) {
            launcher.showHomeView();
        }
    }

    function beginHeaderItemPlacement(target) {
        if (target !== "clock" && target !== "date" && target !== "weather") {
            return;
        }
        root.placementAppletId = -1;
        root.placementHeaderTarget = target;
        const saved = root.readHeaderItemPositions()[target];
        root.placementHeaderOffsetX = saved && Number.isFinite(Number(saved.x)) ? Number(saved.x) : 0;
        root.placementHeaderOffsetY = saved && Number.isFinite(Number(saved.y)) ? Number(saved.y) : 0;
        Qt.callLater(() => {
            if (root.placementActive && typeof placementInput !== "undefined" && placementInput) {
                placementInput.forceActiveFocus();
            }
        });
    }

    function widgetScaleFor(appletId) {
        const value = Number(widgetScales[String(appletId)]);
        if (!isFinite(value) || value <= 0) {
            return 1.0;
        }
        return Math.max(0.5, Math.min(7.5, value));
    }

    function mapBounds(sourceItem, bounds) {
        const topLeft = sourceItem.mapToItem(root, bounds.x, bounds.y);
        return { x: topLeft.x, y: topLeft.y, width: bounds.width, height: bounds.height };
    }

    function placementPositionAllowed(normalizedX, normalizedY) {
        // Placing widgets anywhere above the rows is intentional: do not
        // block on the header, hero text, indicators or other widgets.
        return normalizedX >= 0 && normalizedX <= 1
            && normalizedY >= 0 && normalizedY <= 1;
    }

    function nearestAllowedPlacementPosition(requestedX, requestedY) {
        if (appletPlacementArea.width <= 0 || appletPlacementArea.height <= 0) {
            return null;
        }
        return {
            x: Math.max(0, Math.min(1, requestedX)),
            y: Math.max(0, Math.min(1, requestedY))
        };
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
        if (root.placementHeaderTarget !== "") {
            const step = 0.01;
            root.placementHeaderOffsetX = Math.max(-0.9, Math.min(0.9, root.placementHeaderOffsetX + dx * step));
            root.placementHeaderOffsetY = Math.max(-0.9, Math.min(0.9, root.placementHeaderOffsetY + dy * step));
            return;
        }
        if (placementAppletId < 0) {
            return;
        }
        const host = appletHostForId(placementAppletId);
        if (!host) {
            return;
        }
        // Move in screen pixels so every widget has the same comfortable
        // arrow-key speed regardless of its size. The position is stored
        // normalized within the available travel range.
        const stepX = Math.max(12, Math.round(Kirigami.Units.gridUnit * 1.5));
        const stepY = Math.max(8, Math.round(Kirigami.Units.gridUnit * 0.75));
        const maxX = Math.max(0, appletPlacementArea.width - host.width);
        const maxY = Math.max(0, appletPlacementArea.height - host.height);
        const currentX = header.placementX * maxX;
        const currentY = header.placementY * maxY;
        const nextX = maxX > 0 ? Math.max(0, Math.min(maxX, currentX + dx * stepX)) / maxX : 0;
        const nextY = maxY > 0 ? Math.max(0, Math.min(maxY, currentY + dy * stepY)) / maxY : 0;
        if (placementPositionAllowed(nextX, nextY)) {
            header.placementX = nextX;
            header.placementY = nextY;
        }
    }

    function placementTargetLabel() {
        if (root.placementHeaderTarget === "clock") {
            return i18n("clock");
        }
        if (root.placementHeaderTarget === "date") {
            return i18n("date");
        }
        if (root.placementHeaderTarget === "weather") {
            return i18n("weather");
        }
        return "";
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
        if (root.placementHeaderTarget !== "") {
            const target = root.placementHeaderTarget;
            const x = root.placementHeaderOffsetX;
            const y = root.placementHeaderOffsetY;
            root.placementHeaderTarget = "";
            if (commit) {
                const positions = root.readHeaderItemPositions();
                positions[target] = { x: x, y: y };
                Plasmoid.configuration.headerItemPositions = JSON.stringify(positions);
            }
            root.placementHeaderOffsetX = 0;
            root.placementHeaderOffsetY = 0;
            root.headerItemPlacementFinished(target, x, y, commit);
            return;
        }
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
            when: root.Window.activeFocusItem !== null || root.keepVisibleDuringOverlay

            PropertyChanges {
                target: root
                opacity: 1
                zoomScale: 1
            }
            StateChangeScript {
                script: {
                    if (root.Window.active) {
                        root.ensureFocus();
                    }
                }
            }
        },
        State {
            name: "unfocused"
            when: root.Window.activeFocusItem === null && !root.keepVisibleDuringOverlay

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
        // The app grid is a full-screen surface over a blurred, darkened
        // background; do not let focused-row hero art and text bleed through.
        heroData: root.gridViewActive ? null : launcher.heroData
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
        downTarget: launcher
        applets: root.applets
        widgetPositions: root.widgetPositions
        placementAppletId: root.placementAppletId
        placementHeaderTarget: root.placementHeaderTarget
        placementHeaderOffsetX: root.placementHeaderOffsetX
        placementHeaderOffsetY: root.placementHeaderOffsetY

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
                    return root.nearestAllowedPlacementPosition(requestedPosition.x, requestedPosition.y);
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
                        ? root.placementPositionAllowed(header.placementX, header.placementY)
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
        visible: root.placementActive
        z: 2
        focus: visible
        activeFocusOnTab: true

    }

    Rectangle {
        id: placementHint
        visible: root.placementActive
        z: 3
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: Kirigami.Units.gridUnit * 1.5
        radius: height / 2
        color: Qt.rgba(0, 0, 0, 0.78)
        border.width: 1
        border.color: Qt.rgba(1, 1, 1, 0.18)
        width: placementHintRow.implicitWidth + Kirigami.Units.gridUnit * 2
        height: placementHintRow.implicitHeight + Kirigami.Units.smallSpacing * 3

        RowLayout {
            id: placementHintRow
            anchors.centerIn: parent
            spacing: Kirigami.Units.largeSpacing

            Controls.Label {
                text: root.placementHeaderTarget !== ""
                    ? i18n("Moving %1", root.placementTargetLabel())
                    : i18n("Moving widget")
                color: "white"
                font.weight: Font.DemiBold
            }

            Controls.Label {
                text: i18n("Arrows move · Enter to place · Esc to cancel")
                color: Qt.rgba(1, 1, 1, 0.75)
            }
        }
    }

    Shortcut {
        sequence: "Left"
        context: Qt.WindowShortcut
        enabled: root.placementActive
        onActivated: root.movePlacement(-1, 0)
    }
    Shortcut {
        sequence: "Right"
        context: Qt.WindowShortcut
        enabled: root.placementActive
        onActivated: root.movePlacement(1, 0)
    }
    Shortcut {
        sequence: "Up"
        context: Qt.WindowShortcut
        enabled: root.placementActive
        onActivated: root.movePlacement(0, -1)
    }
    Shortcut {
        sequence: "Down"
        context: Qt.WindowShortcut
        enabled: root.placementActive
        onActivated: root.movePlacement(0, 1)
    }
    Shortcut {
        sequence: "Return"
        context: Qt.WindowShortcut
        enabled: root.placementActive
        onActivated: root.finishPlacement(true)
    }
    Shortcut {
        sequence: "Enter"
        context: Qt.WindowShortcut
        enabled: root.placementActive
        onActivated: root.finishPlacement(true)
    }
    Shortcut {
        sequence: "Space"
        context: Qt.WindowShortcut
        enabled: root.placementActive
        onActivated: root.finishPlacement(true)
    }
    Shortcut {
        sequence: "Escape"
        context: Qt.WindowShortcut
        enabled: root.placementActive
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

        navigationUp: header
        KeyNavigation.backtab: header
        KeyNavigation.up: header
    }
}
