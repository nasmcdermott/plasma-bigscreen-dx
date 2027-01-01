// SPDX-FileCopyrightText: 2015 Marco Martin <mart@kde.org>
// SPDX-FileCopyrightText: 2019 Aditya Mehra <aix.m@outlook.com>
// SPDX-FileCopyrightText: 2025 Devin Lin <devin@kde.org>
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as Controls
import QtQuick.Window
import Qt5Compat.GraphicalEffects
import org.kde.taskmanager as TaskManager

import org.kde.plasma.plasmoid
import org.kde.kquickcontrolsaddons
import org.kde.private.biglauncher
import org.kde.bigscreen.controllerhandler as ControllerHandler
import org.kde.bigscreen.shell as BigscreenShell
import org.kde.bigscreen as Bigscreen
import org.kde.bigscreen.ui as BigscreenUI

import "launcher"
import "homeoverlay"
import "search" as Search

ContainmentItem {
    id: root
    Layout.minimumWidth: Screen.desktopAvailableWidth
    Layout.minimumHeight: Screen.desktopAvailableHeight * 0.6

    property Item wallpaper
    property var appletInstances: []
    property string pendingWidgetPlacementPlugin: ""
    property int placingAppletId: -1
    property bool placingNewWidget: false

    function configureWallpaper() {
        Plasmoid.internalAction("configure").trigger();
    }

    function activateHome() {
        if (homeOverlayWindow.visible) {
            homeOverlayWindow.hideOverlay();
        } else {
            homeOverlayWindow.showOverlay();
        }
    }

    // Action for when Meta key is pressed
    Plasmoid.onActivated: {
        root.activateHome();
    }

    Connections {
        target: BigLauncherDbusAdapterInterface

        function onActivateWallpaperSelectorRequested() {
            root.configureWallpaper();
        }

        // Sync D-Bus configuration changes to Plasmoid.configuration
        function onUseColoredTilesChanged(coloredTiles) {
            Plasmoid.configuration.coloredTiles = coloredTiles;
        }
        function onUseWallpaperBlurChanged(wallpaperBlur) {
            Plasmoid.configuration.wallpaperBlur = wallpaperBlur;
        }
        function onShowWatchNextChanged(showWatchNext) {
            Plasmoid.configuration.showWatchNext = showWatchNext;
        }
        function onShowWeatherChanged(showWeather) {
            Plasmoid.configuration.showWeather = showWeather;
        }
        function onWeatherLocationChanged(weatherLocation) {
            Plasmoid.configuration.weatherLocation = weatherLocation;
        }
        function onWeatherUnitsChanged(weatherUnits) {
            Plasmoid.configuration.weatherUnits = weatherUnits;
        }
        function onShowWeatherLocationChanged(showWeatherLocation) {
            Plasmoid.configuration.showWeatherLocation = showWeatherLocation;
        }
        function onShowHeroChanged(showHero) {
            Plasmoid.configuration.showHero = showHero;
        }
        function onHeroGradientsChanged(heroGradients) {
            Plasmoid.configuration.heroGradients = heroGradients;
        }
        function onSteamGridDbApiKeyChanged(steamGridDbApiKey) {
            Plasmoid.configuration.steamGridDbApiKey = steamGridDbApiKey;
        }
        function onBoldRowTitlesChanged(boldRowTitles) {
            Plasmoid.configuration.boldRowTitles = boldRowTitles;
        }
        function onShowRecentChanged(showRecent) {
            Plasmoid.configuration.showRecent = showRecent;
        }
        function onShowApplicationsChanged(showApplications) {
            Plasmoid.configuration.showApplications = showApplications;
        }
        function onShowGamesChanged(showGames) {
            Plasmoid.configuration.showGames = showGames;
        }
        function onClockScaleChanged(clockScale) {
            Plasmoid.configuration.clockScale = clockScale;
        }
        function onClockWeightChanged(clockWeight) {
            Plasmoid.configuration.clockWeight = clockWeight;
        }
        function onClockLetterSpacingChanged(clockLetterSpacing) {
            Plasmoid.configuration.clockLetterSpacing = clockLetterSpacing;
        }
        function onClockShowSecondsChanged(clockShowSeconds) {
            Plasmoid.configuration.clockShowSeconds = clockShowSeconds;
        }
        function onClockShowClockChanged(clockShowClock) {
            Plasmoid.configuration.clockShowClock = clockShowClock;
        }
        function onClockShowDateChanged(clockShowDate) {
            Plasmoid.configuration.clockShowDate = clockShowDate;
        }
    }

    function updateCursorShortcuts() {
        const anyShellSurface = root.placingAppletId >= 0
            || homeOverlayWindow.visible
            || (searchWindow !== null && searchWindow.visible)
            || (favsManagerWindowView !== null && favsManagerWindowView.visible);

        // Arrow keys + D-pad: captured for cursor only in regular apps; inside
        // any shell surface they must navigate the shell itself.
        Shortcuts.setCursorShortcuts(ControllerHandler.ControllerHandlerStatus.pointerNavigationEnabled
            && !anyShellSurface);

        // Tell the inputhandler daemon so gamepad/CEC D-pad also passes through.
        ControllerHandler.ControllerHandlerStatus.setOverlayVisibility(anyShellSurface);
    }

    Connections {
        target: Shortcuts

        function onCursorNudge(dx, dy) {
            ControllerHandler.ControllerHandlerStatus.nudgeCursor(dx, dy);
        }
        function onCursorClick(button) {
            ControllerHandler.ControllerHandlerStatus.clickCursor(button);
        }
        function onCursorOff() {
            ControllerHandler.ControllerHandlerStatus.setPointerNavigationEnabled(false);
            root.updateCursorShortcuts();
        }

        function onToggleHomeScreen() {
            if (homeOverlayWindow.visible) {
                homeOverlayWindow.hideOverlay();
            }
            tasksModel.minimizeAllTasks();
        }

        function onToggleSearch() {
            if (searchWindow.visible) {
                searchWindow.hideOverlay();
            } else {
                searchWindow.showOverlay();
            }
        }
    }

    Connections {
        target: Plasmoid

        function onOpenTasksRequested() {
            homeOverlayWindow.showOverlay();
            homeOverlayWindow.openTasks();
        }

        function onOpenSearchRequested() {
            searchWindow.showOverlay();
        }

        function onOpenHomeOverlayRequested() {
            homeOverlayWindow.showOverlay();
        }

        function onMinimizeAllTasksRequested() {
            tasksModel.minimizeAllTasks();
        }
    }

    Connections {
        target: Plasmoid.containment
        ignoreUnknownSignals: true

        function onAppletAdded(applet, geometryHint) {
            root.addApplet(applet);
            if (root.pendingWidgetPlacementPlugin !== "" && applet.pluginName === root.pendingWidgetPlacementPlugin) {
                root.pendingWidgetPlacementPlugin = "";
                root.placingNewWidget = true;
                root.startWidgetPlacement(applet.id);
            }
        }

        function onAppletAboutToBeRemoved(applet) {
            root.removeApplet(applet);
        }
    }

    Connections {
        target: ControllerHandler.ControllerHandlerStatus

        function onHomeActionRequested() {
            root.activateHome();
        }

        function onSdlControllerAdded(name) {
            Plasmoid.showOSD(i18n("Controller added: %1", name), "input-gamepad-symbolic");
        }

        function onSdlControllerRemoved(name) {
            Plasmoid.showOSD(i18n("Controller removed: %1", name), "input-gamepad-symbolic");
        }

        function onCecControllerAdded(name) {
            Plasmoid.showOSD(i18n("Remote added: %1", name), "input-tvremote-symbolic");
        }

        function onCecControllerRemoved(name) {
            Plasmoid.showOSD(i18n("Remote removed: %1", name), "input-tvremote-symbolic");
        }

        function onInputSuppressedChanged(suppressed, automatic) {
            const systemTakingOver = i18n("System taking over controller input");
            if (automatic) {
                if (suppressed) {
                    Plasmoid.showOSD(i18n("Application taking over controller input"), "input-gamepad-symbolic");
                } else {
                    Plasmoid.showOSD(systemTakingOver, "input-gamepad-symbolic");
                }
            }
        }
    }

    Connections {
        target: Plasmoid.configuration
        function onWidgetPositionsChanged() {
            homeScreen.widgetPositions = homeScreen.readWidgetPositions();
        }
        function onWidgetScalesChanged() {
            homeScreen.widgetScales = homeScreen.readWidgetScales();
        }
    }

    Connections {
        target: favsManagerWindowView
        function onWidgetPlacementRequested(pluginName) {
            root.pendingWidgetPlacementPlugin = pluginName;
            favsManagerWindowView.hideOverlay();
        }
        function onWidgetMoveRequested(appletId) {
            root.placingNewWidget = false;
            root.startWidgetPlacement(appletId);
        }
    }

    Connections {
        target: homeScreen
        function onWidgetPlacementFinished(appletId, x, y, commit) {
            root.finishWidgetPlacement(appletId, x, y, commit);
        }
    }

    // Trigger home overlay for back action
    BigscreenUI.BackHandler.onActivated: {
        Bigscreen.NavigationRumble.playNavigationRumble();
        if (root.placingAppletId >= 0) {
            homeScreen.finishPlacement(false);
        } else {
            homeOverlayWindow.showOverlay();
        }
    }

    PowerManagementItem {
        id: pmInhibitItem
        inhibit: BigscreenShell.Settings.pmInhibitionEnabled
    }

    Component.onCompleted: {
        root.updateCursorShortcuts();
        for (var i = 0; i < Plasmoid.applets.length; ++i) {
            root.addApplet(Plasmoid.applets[i]);
        }
    }

    function startWidgetPlacement(appletId) {
        root.placingAppletId = appletId;
        homeScreen.placementAppletId = appletId;
        root.updateCursorShortcuts();
        Qt.callLater(homeScreen.focusPlacingApplet);
    }

    function addApplet(applet) {
        if (!applet || appletInstances.some(instance => instance.applet === applet)) {
            return;
        }

        const appletItem = root.itemFor(applet);
        if (!appletItem) {
            return;
        }

        appletItem.visible = true;
        appletItem.expanded = false;
        appletInstances = appletInstances.concat([{ applet: applet, item: appletItem }]);
    }

    function finishWidgetPlacement(appletId, x, y, commit) {
        if (commit) {
            let positions = {};
            try {
                positions = JSON.parse(Plasmoid.configuration.widgetPositions || "{}");
                if (!positions || typeof positions !== "object" || Array.isArray(positions)) {
                    positions = {};
                }
            } catch (error) {
                positions = {};
            }
            positions[String(appletId)] = { x: x, y: y };
            Plasmoid.configuration.widgetPositions = JSON.stringify(positions);
        } else if (root.placingNewWidget) {
            const applet = Plasmoid.applets.find(candidate => candidate.id === appletId);
            const removeAction = applet ? applet.internalAction("remove") : null;
            if (removeAction && removeAction.enabled) {
                removeAction.trigger();
            }
        }

        root.placingAppletId = -1;
        root.placingNewWidget = false;
        root.pendingWidgetPlacementPlugin = "";
        root.updateCursorShortcuts();
        Qt.callLater(() => favsManagerWindowView.showOverlay());
    }

    function removeApplet(applet) {
        const remainingInstances = [];
        for (let i = 0; i < appletInstances.length; ++i) {
            const instance = appletInstances[i];
            if (instance.applet === applet) {
                instance.item.parent = null;
            } else {
                remainingInstances.push(instance);
            }
        }
        appletInstances = remainingInstances;
    }

    TaskManager.TasksModel {
        id: tasksModel
        filterByVirtualDesktop: false
        filterByActivity: false
        filterNotMaximized: false
        filterByScreen: false
        filterHidden: true
        groupMode: TaskManager.TasksModel.GroupDisabled

        function minimizeAllTasks() {
            for (var i = 0; i < tasksModel.count; i++) {
                const idx = tasksModel.makeModelIndex(i);
                tasksModel.requestToggleMinimized(idx);
            }
        }
    }

    // Shell windows
    StartupFeedbackWindow {
        id: feedbackWindow
    }

    Search.SearchWindow {
        id: searchWindow
    }

    FavoritesManager {
        id: favsManagerWindowView
    }


    Connections {
        target: ControllerHandler.ControllerHandlerStatus
        function onPointerNavigationEnabledChanged() {
            root.updateCursorShortcuts();
        }
    }

    Connections {
        target: homeOverlayWindow
        function onVisibleChanged() {
            root.updateCursorShortcuts();
        }
    }

    Connections {
        target: searchWindow
        function onVisibleChanged() {
            root.updateCursorShortcuts();
        }
    }

    Connections {
        target: favsManagerWindowView
        function onVisibleChanged() {
            root.updateCursorShortcuts();
        }
    }

    HomeOverlayWindow {
        id: homeOverlayWindow

        onShowLauncher: {
            searchWindow.hideOverlay();
            favsManagerWindowView.hideOverlay();
        }
        onMinimizeAllTasksRequested: tasksModel.minimizeAllTasks()
        onSearchRequested: Plasmoid.openSearch()
        onSettingsRequested: Plasmoid.openSettings()
    }

    // Homescreen background - only loaded when wallpaperBlur setting is enabled
    Loader {
        id: wallpaperBlurLoader
        anchors.fill: parent
        active: Plasmoid.configuration.wallpaperBlur

        sourceComponent: Item {
            id: wallpaperBlur
            anchors.fill: parent

            readonly property real downscale: 4

            // Only take samples from wallpaper when we need the blur for performance
            ShaderEffectSource {
                id: controlledWallpaperSource
                width: blur.width
                height: blur.height
                textureSize: Qt.size(width, height)

                sourceItem: Plasmoid.wallpaperGraphicsObject
                live: homeScreen.blurBackground
                hideSource: false
                visible: false
            }

            // Wallpaper blur
            // We attempted to use MultiEffect in the past, but it had very poor performance
            FastBlur {
                id: blur
                radius: 50 / wallpaperBlur.downscale
                cached: true
                source: controlledWallpaperSource
                width: Math.ceil(parent.width / wallpaperBlur.downscale)
                height: Math.ceil(parent.height / wallpaperBlur.downscale)
                transformOrigin: Item.TopLeft
                scale: wallpaperBlur.downscale
                visible: true // Don't load and unload, which is laggy
                opacity: homeScreen.blurBackground ? 1 : 0

                Behavior on opacity { NumberAnimation { duration: 500; easing.type: Easing.OutCubic; } }
            }
        }
    }

    // Background darken scrim
    Rectangle {
        anchors.fill: parent
        opacity: homeScreen.darkenBackground ? 1 : 0.75
        Behavior on opacity { NumberAnimation { duration: 500; easing.type: Easing.OutCubic; } }

        gradient: Gradient {
            GradientStop { position: 0; color: Qt.rgba(0, 0, 0, 0.45) }
            GradientStop { position: 0.4; color: Qt.rgba(0, 0, 0, 0.55) }
            GradientStop { position: 1; color: Qt.rgba(0, 0, 0, 0.85) }
        }
    }

    // The homescreen's contents
    HomeScreen {
        id: homeScreen
        anchors.fill: parent
        applets: root.appletInstances
    }
}
