/*
    SPDX-FileCopyrightText: 2019 Aditya Mehra <aix.m@outlook.com>
    SPDX-FileCopyrightText: 2015 Marco Martin <mart@kde.org>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as Controls
import QtQuick.Window

import org.kde.plasma.plasmoid
import org.kde.plasma.core as PlasmaCore
import org.kde.kquickcontrolsaddons
import org.kde.bigscreen as Launcher
import org.kde.private.biglauncher
import org.kde.kirigami as Kirigami
import org.kde.bigscreen.shell as BigscreenShell

FocusScope {
    id: root

    property real leftMargin
    property real rightMargin
    // Focus target above the home rows (the header indicators).
    property Item navigationUp

    // Space at the top covered by the header
    property real topReservedHeight
    readonly property real firstRowTop: currentView === LauncherMenu.CurrentView.Grid
        ? launcherGridView.firstRowTop : launcherHome.firstRowTop
    readonly property real currentRowTop: currentView === LauncherMenu.CurrentView.Grid
        ? root.height : launcherHome.currentRowTop

    readonly property int reservedSpaceForLabel: metrics.height

    // Whether the view has scrolled down at least one row
    readonly property bool scrolledDown:
        currentView == LauncherMenu.CurrentView.Home ? launcherHome.scrolledDown : true

    // Hero data pass-through for the full-screen backdrop in HomeScreen
    readonly property var heroData: launcherHome.heroData

    enum CurrentView {
        Home = 0,
        Grid = 1
    }
    property int currentView: LauncherMenu.CurrentView.Home;

    function showHomeView() {
        currentView = LauncherMenu.CurrentView.Home;
    }

    // Re-establish real keyboard/remote focus on the active launcher view.
    // Unlike forceActiveFocus() on this FocusScope this always walks down to
    // the focused row's current delegate, even if activeFocus was stale.
    function rehomeFocus() {
        root.forceActiveFocus();
        if (currentView == LauncherMenu.CurrentView.Grid) {
            launcherGridView.rehomeFocus();
        } else {
            launcherHome.rehomeFocus();
        }
    }

    // HomeHero override API, set by HomeScreen
    property var heroApi: null

    function showOptions(app, mover) {
        optionsDrawer.mover = mover;
        optionsDrawer.openFor(app, root.Window.activeFocusItem);
    }

    readonly property Item windowOverlay: Controls.Overlay.overlay

    AppOptionsDrawer {
        id: optionsDrawer
        parent: root.windowOverlay
        heroApi: root.heroApi
        pinPad: pinPad

        // Favorite card to move with the "Move" action
        property Item mover

        onMoveRequested: {
            if (mover) {
                mover.startMoving();
            }
        }
    }

    // Parental PIN gate: one overlay instance for the whole launcher, the
    // same window-overlay parenting the options drawer uses.
    PinPadOverlay {
        id: pinPad
        parent: root.windowOverlay
        parental: ParentalControl
    }

    // Lock-check shared with every launching view.
    // Matches "org.x.y.desktop" and Recent-row resource URIs
    // ("applications:org.x.y.desktop") on the bare storage id.
    function isLocked(storageId) {
        const locks = Plasmoid.configuration.lockedApps ?? [];
        const bare = String(storageId).replace(/^applications:/, "");
        if (locks.includes(storageId) || locks.includes(bare)) {
            return true;
        }
        for (const l of locks) {
            if (String(l).replace(/^applications:/, "") === bare) {
                return true;
            }
        }
        return false;
    }

    function gateLaunch(storageId, name, proceed) {
        if (!root.isLocked(storageId)) {
            proceed();
            return;
        }
        console.warn("[parental] gated:", storageId);
        pinPad.requestVerify(name, proceed);
    }

    onActiveFocusChanged: {
        if (activeFocus) {
            if (currentView == LauncherMenu.CurrentView.Home){
                if (!launcherHome.activeFocus) launcherHome.rehomeFocus();
            } else {
                if (!launcherGridView.activeFocus) launcherGridView.rehomeFocus();
            }
        }
    }

    Connections {
        target: Plasmoid

        function onToggleLauncherGridRequested() {
            if (currentView == LauncherMenu.CurrentView.Home){
                currentView = LauncherMenu.CurrentView.Grid
            } else{
                currentView = LauncherMenu.CurrentView.Home
            }
        }
    }

    Controls.Label {
        id: metrics
        text: "M\nM"
        visible: false
    }

    LauncherHome {
        id: launcherHome
        opacity: currentView == LauncherMenu.CurrentView.Home ? 1 : 0
        visible: opacity > 0
        enabled: currentView == LauncherMenu.CurrentView.Home
        anchors {
            fill: parent
            leftMargin: root.leftMargin
            rightMargin: root.rightMargin
        }
        navigationUp: root.navigationUp
        bottomMargin: root.leftMargin
        topReservedHeight: root.topReservedHeight

        gateIsLocked: root.isLocked
        heroApi: root.heroApi
        onOptionsRequested: (app, mover) => root.showOptions(app, mover)
        onLaunchGateRequested: (storageId, name, proceed) => root.gateLaunch(storageId, name, proceed)


        Behavior on opacity {
            NumberAnimation {
                // Set shorter animation speed to disappear
                duration: BigscreenShell.Settings.reduceMotion ? 0 : (currentView == LauncherMenu.CurrentView.Home ? 300 : 500)
                easing.type: Easing.OutCubic
            }
        }
    }

    LauncherGridView {
        id: launcherGridView
        gateIsLocked: root.isLocked
        launchGate: root.gateLaunch
        heroApi: root.heroApi
        opacity: currentView == LauncherMenu.CurrentView.Grid ? 1 : 0
        visible: opacity > 0
        enabled: currentView == LauncherMenu.CurrentView.Grid
        anchors {
            fill: parent
            leftMargin: root.leftMargin
            rightMargin: root.rightMargin
            topMargin: currentView == LauncherMenu.CurrentView.Grid ? 0 : root.height / 4
        }

        onOptionsRequested: (app) => root.showOptions(app, null)

        Behavior on opacity {
            NumberAnimation {
                // Set shorter animation speed to disappear
                duration: BigscreenShell.Settings.reduceMotion ? 0 : (currentView == LauncherMenu.CurrentView.Grid ? 300 : 500)
                easing.type: Easing.OutCubic
            }
        }

        Behavior on anchors.topMargin {
            NumberAnimation {
                duration: BigscreenShell.Settings.reduceMotion ? 0 : 500
                easing.type: Easing.OutCubic
            }
        }
    }
}
