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

    // Consistent, comfortable mouse-wheel scrolling for every Flickable in
    // the home process (home grid, overlay, widget browser, tasks, search).
    Bigscreen.WheelScroller {}
    Layout.minimumWidth: Screen.desktopAvailableWidth
    Layout.minimumHeight: Screen.desktopAvailableHeight * 0.6

    property Item wallpaper
    property var appletInstances: []
    property string pendingWidgetPlacementPlugin: ""
    property int placingAppletId: -1
    property bool placingNewWidget: false
    property bool placingHeaderItem: false
    property bool pendingReplaceBuiltInClock: false
    property bool pendingClockWasVisible: false
    property bool homeReturnPending: false
    property bool launchpadClosingForHome: false
    property bool focusHomeForce: false
    property bool focusHomeRehome: false
    property int focusHomeAttempts: 0

    // Re-activate the shell window and put real keyboard/remote focus back on
    // the home surface. Needed after minimizeAllTasks(), and after a shell
    // restart while "Keep home screen visible in quick settings" is enabled:
    // the home stays painted even when KWin has left no active window, which
    // used to eat all arrow-key navigation.
    Timer {
        id: focusHomeTimer
        interval: 180
        repeat: false
        onTriggered: root.ensureHomeFocus(root.focusHomeForce, root.focusHomeRehome)
    }

    function anyOverlaySurfaceVisible() {
        return homeOverlayWindow.visible
            || (searchWindow !== null && searchWindow.visible)
            || (favsManagerWindowView !== null && favsManagerWindowView.visible);
    }

    // Whether an application window (Discover, Settings, ...) is open on
    // screen. Those own the keyboard/remote while they are not minimized;
    // closing a shell overlay over one of them must hand focus back to the
    // app instead of activating the home window.
    function appWindowOnScreen() {
        for (let i = 0; i < tasksModel.count; ++i) {
            const modelIndex = tasksModel.makeModelIndex(i);
            if (tasksModel.data(modelIndex, TaskManager.AbstractTasksModel.IsWindow)
                    && !tasksModel.data(modelIndex, TaskManager.AbstractTasksModel.IsMinimized)
                    && !tasksModel.data(modelIndex, TaskManager.AbstractTasksModel.SkipTaskbar)) {
                return true;
            }
        }
        return false;
    }

    function ensureHomeFocus(force, rehome) {
        if (rehome === true) {
            focusHomeRehome = true;
        }
        // The quick-settings power button hides the overlay and then hands
        // focus to the logout greeter. Do not re-activate home in that gap:
        // the repeated focus timer would otherwise pull focus back from the
        // greeter a few milliseconds after it opens, closing it immediately.
        if (homeOverlayWindow && homeOverlayWindow.powerMenuPending) {
            focusHomeAttempts = 0;
            focusHomeTimer.stop();
            return;
        }
        // Never steal keyboard focus from a shell surface. Visible overlays
        // own focus until they close (the buttons/windows themselves restore
        // home focus when they go away).
        if (root.anyOverlaySurfaceVisible()) {
            focusHomeAttempts = 0;
            focusHomeTimer.stop();
            return;
        }
        // An out-of-process launcher plasmoid owns focus while its window is
        // open; re-homing underneath it steals focus and closes its dialog.
        if (Plasmoid.launchpadActive) {
            focusHomeAttempts = 0;
            focusHomeTimer.stop();
            return;
        }
        // An open app window owns input; leaving quick settings (or starting
        // the shell) on top of an app must not pull focus back into the
        // launcher. returnToHome() passes force=true because it explicitly
        // minimizes every app window first.
        if (!force && root.appWindowOnScreen()) {
            focusHomeForce = false;
            focusHomeAttempts = 0;
            focusHomeTimer.stop();
            return;
        }
        if (root.Window.window && !root.Window.window.active) {
            root.Window.window.requestActivate();
        }
        if (homeScreen.Window.active) {
            focusHomeForce = false;
            focusHomeRehome = false;
            focusHomeAttempts = 0;
            homeScreen.ensureFocus(rehome === true);
        } else if (focusHomeAttempts < 25) {
            focusHomeAttempts += 1;
            focusHomeTimer.restart();
        } else {
            focusHomeForce = false;
        }
    }

    function returnToHome() {
        root.homeReturnPending = true;
        if (homeScreen.placementActive) {
            homeScreen.finishPlacement(false);
        }
        if (homeOverlayWindow.visible) {
            homeOverlayWindow.hideOverlayImmediately();
        }
        if (searchWindow !== null && searchWindow.visible) {
            searchWindow.hideOverlayImmediately();
        }
        if (favsManagerWindowView !== null && favsManagerWindowView.visible) {
            favsManagerWindowView.hideOverlayImmediately();
        }
        tasksModel.minimizeAllTasks();
        if (Plasmoid.launchpadActive) {
            root.launchpadClosingForHome = true;
            Plasmoid.closeLaunchpad();
        }
        homeScreen.showLauncherHome();
        focusHomeAttempts = 0;
        focusHomeForce = true;
        ensureHomeFocus(true, true);
        if (!root.Window.active) {
            focusHomeTimer.restart();
        }
        Qt.callLater(() => {
            root.homeReturnPending = false;
        });
    }

    function configureWallpaper() {
        Plasmoid.internalAction("configure").trigger();
    }

    function activateHome() {
        if ((searchWindow !== null && searchWindow.visible)
                || (favsManagerWindowView !== null && favsManagerWindowView.visible)
                || homeScreen.gridViewActive
                || Plasmoid.launchpadActive) {
            root.returnToHome();
            return;
        }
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
        function onSearchLauncherAppChanged(searchLauncherApp) {
            Plasmoid.configuration.searchLauncherApp = searchLauncherApp;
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

    function configuredSearchLauncher() {
        const value = Plasmoid.configuration.searchLauncherApp;
        return value ? String(value) : "";
    }

    function openConfiguredSearch() {
        const launcherApp = root.configuredSearchLauncher();
        if (homeOverlayWindow.visible) {
            homeOverlayWindow.hideOverlay();
        }
        if (favsManagerWindowView !== null && favsManagerWindowView.visible) {
            favsManagerWindowView.hideOverlayImmediately();
        }
        if (launcherApp !== "") {
            if (searchWindow.visible) {
                searchWindow.hideOverlay();
            }
            if (Plasmoid.openLaunchpad(launcherApp)) {
                return;
            }
        }
        searchWindow.showOverlay();
    }

    function updateCursorShortcuts() {
        const anyShellSurface = root.placingAppletId >= 0
            || root.placingHeaderItem
            || homeScreen.placementActive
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
            root.returnToHome();
        }

        function onToggleSearch() {
            if (searchWindow.visible) {
                searchWindow.hideOverlay();
            } else {
                root.openConfiguredSearch();
            }
        }
    }

    Connections {
        target: Bigscreen.Global

        function onHomeFocusRequested() {
            root.focusHomeAttempts = 0;
            root.focusHomeForce = true;
            root.focusHomeRehome = true;
            root.ensureHomeFocus(true, true);
            if (!root.Window.active) {
                focusHomeTimer.restart();
            }
        }
    }

    Connections {
        target: tasksModel

        function onCountChanged() {
            if (root.anyOverlaySurfaceVisible() || root.appWindowOnScreen()) {
                return;
            }
            Qt.callLater(() => root.ensureHomeFocus(false, true));
        }
    }

    Connections {
        target: Plasmoid

        function onOpenTasksRequested() {
            homeOverlayWindow.showOverlay();
            homeOverlayWindow.openTasks();
        }

        function onOpenSearchRequested() {
            root.openConfiguredSearch();
        }

        function onOpenHomeOverlayRequested() {
            homeOverlayWindow.showOverlay();
        }

        function onMinimizeAllTasksRequested() {
            tasksModel.minimizeAllTasks();
        }

        function onLaunchpadActiveChanged() {
            root.updateCursorShortcuts();
            if (Plasmoid.launchpadActive) {
                root.launchpadClosingForHome = false;
                focusHomeAttempts = 0;
                focusHomeTimer.stop();
                return;
            }
            if (root.launchpadClosingForHome) {
                root.launchpadClosingForHome = false;
                focusHomeAttempts = 0;
                focusHomeForce = true;
                root.ensureHomeFocus(true, true);
                if (!root.Window.active) {
                    focusHomeTimer.restart();
                }
                return;
            }
            // Only re-home if the shell window is already active; never pull
            // focus back from an application that opened in the meantime.
            if (root.Window.active) {
                Qt.callLater(() => root.ensureHomeFocus(false, true));
            }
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
                if (root.pendingReplaceBuiltInClock) {
                    root.pendingClockWasVisible = Plasmoid.configuration.clockShowClock !== false;
                    if (root.pendingClockWasVisible) {
                        Plasmoid.configuration.clockShowClock = false;
                    }
                }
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
            if (root.anyOverlaySurfaceVisible() || homeScreen.gridViewActive) {
                root.returnToHome();
            } else {
                root.activateHome();
            }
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
            root.pendingReplaceBuiltInClock = false;
            root.pendingClockWasVisible = false;
            root.pendingWidgetPlacementPlugin = pluginName;
            favsManagerWindowView.hideOverlay();
        }
        function onWidgetClockPlacementRequested(pluginName) {
            root.pendingReplaceBuiltInClock = true;
            root.pendingClockWasVisible = false;
            root.pendingWidgetPlacementPlugin = pluginName;
            favsManagerWindowView.hideOverlay();
        }
        function onWidgetMoveRequested(appletId) {
            root.placingNewWidget = false;
            root.pendingReplaceBuiltInClock = false;
            root.pendingClockWasVisible = false;
            root.startWidgetPlacement(appletId);
        }
        function onHeaderItemMoveRequested(target) {
            root.placingHeaderItem = true;
            root.updateCursorShortcuts();
            Qt.callLater(() => homeScreen.beginHeaderItemPlacement(target));
        }
    }

    Connections {
        target: homeScreen
        function onWidgetPlacementFinished(appletId, x, y, commit) {
            root.finishWidgetPlacement(appletId, x, y, commit);
        }
        function onHeaderItemPlacementFinished(target, x, y, commit) {
            root.placingHeaderItem = false;
            root.updateCursorShortcuts();
            if (!root.homeReturnPending) {
                Qt.callLater(() => favsManagerWindowView.showOverlay());
            }
        }
    }

    // Trigger home overlay for back action
    BigscreenUI.BackHandler.onActivated: {
        Bigscreen.NavigationRumble.playNavigationRumble();
        if (homeScreen.placementActive) {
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
        // A shell restarted by systemd can start behind/minimized windows or
        // with no active window when keepHomeScreenVisible is enabled.
        Qt.callLater(() => root.ensureHomeFocus(false, true));
        focusHomeTimer.restart();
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
            if (root.pendingReplaceBuiltInClock && root.pendingClockWasVisible) {
                Plasmoid.configuration.clockShowClock = true;
            }
        }

        root.placingAppletId = -1;
        root.placingNewWidget = false;
        root.pendingReplaceBuiltInClock = false;
        root.pendingClockWasVisible = false;
        root.pendingWidgetPlacementPlugin = "";
        root.updateCursorShortcuts();
        if (!root.homeReturnPending) {
            Qt.callLater(() => favsManagerWindowView.showOverlay());
        }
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
            if (homeOverlayWindow.visible) {
                focusHomeAttempts = 0;
                focusHomeTimer.stop();
            } else if (!homeOverlayWindow.powerMenuPending) {
                Qt.callLater(() => root.ensureHomeFocus(false, true));
            } else {
                focusHomeAttempts = 0;
                focusHomeTimer.stop();
            }
        }

        function onPowerMenuPendingChanged() {
            if (homeOverlayWindow.powerMenuPending) {
                root.focusHomeAttempts = 0;
                focusHomeTimer.stop();
                return;
            }
            if (root.Window.active && !root.anyOverlaySurfaceVisible() && !root.appWindowOnScreen()) {
                Qt.callLater(() => root.ensureHomeFocus(false, true));
            }
        }
    }

    Connections {
        target: searchWindow
        function onVisibleChanged() {
            root.updateCursorShortcuts();
            if (searchWindow.visible) {
                focusHomeAttempts = 0;
                focusHomeTimer.stop();
            } else {
                Qt.callLater(() => root.ensureHomeFocus(false, true));
            }
        }
    }

    Connections {
        target: favsManagerWindowView
        function onVisibleChanged() {
            root.updateCursorShortcuts();
            if (favsManagerWindowView.visible) {
                focusHomeAttempts = 0;
                focusHomeTimer.stop();
            } else {
                Qt.callLater(() => root.ensureHomeFocus(false, true));
            }
        }
    }

    // The shell window itself can regain active state (from an app window or
    // from another shell surface) while activeFocusItem is stale. Always
    // re-home to a live control when that happens; otherwise arrows/Enter can
    // silently stop working until quick settings is opened and closed.
    Connections {
        target: root.Window.window
        enabled: target !== null

        function onActiveChanged() {
            if (!root.Window.active) {
                return;
            }
            if (homeOverlayWindow.powerMenuPending) {
                return;
            }
            root.focusHomeAttempts = 0;
            root.focusHomeForce = false;
            root.ensureHomeFocus(false, true);
        }

        function onActiveFocusItemChanged() {
            if (!root.Window.active || root.anyOverlaySurfaceVisible() || root.appWindowOnScreen()) {
                return;
            }
            const item = root.Window.activeFocusItem;
            // A QQC2.Popup (app options drawer, dialogs) lives in the window's
            // overlay layer outside the homescreen item. That popup owns the
            // focus while it is open; never pull focus back into the launcher.
            if (item && !homeScreen.isDescendantOfRoot(item)) {
                return;
            }
            Qt.callLater(() => root.ensureHomeFocus(false, false));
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
        // The app grid always uses a blurred, darkened backdrop even when
        // wallpaper blur is disabled for the normal home screen.
        active: Plasmoid.configuration.wallpaperBlur || homeScreen.gridViewActive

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
