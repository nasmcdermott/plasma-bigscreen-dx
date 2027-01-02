// SPDX-FileCopyrightText: 2026 Devin Lin <devin@kde.org>
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Layouts
import QtQuick.Window
import QtQuick.Templates as T
import QtQuick.Controls as QQC2

import org.kde.kirigami as Kirigami
import org.kde.plasma.private.nanoshell as NanoShell
import org.kde.plasma.plasmoid
import org.kde.private.biglauncher
import org.kde.bigscreen as Bigscreen
import org.kde.bigscreen.ui as BigscreenUI
import org.kde.bigscreen.shell as BigscreenShell
import org.kde.bigscreen.controllerhandler as ControllerHandler
import org.kde.layershell as LayerShell

Window {
    id: window

    LayerShell.Window.scope: "utility"
    LayerShell.Window.anchors: LayerShell.Window.AnchorTop | LayerShell.Window.AnchorLeft | LayerShell.Window.AnchorRight | LayerShell.Window.AnchorBottom
    LayerShell.Window.layer: LayerShell.Window.LayerOverlay
    LayerShell.Window.exclusionZone: -1

    signal showLauncher()
    signal minimizeAllTasksRequested()
    signal searchRequested()
    signal settingsRequested()

    property bool _pendingScreenshot: false
    // Set while handing off to the logout/power greeter after hiding the
    // overlay. The home window must not try to re-activate itself during the
    // hand-off, otherwise it steals focus back from the greeter and the
    // greeter closes itself immediately.
    property bool powerMenuPending: false

    Kirigami.Theme.inherit: false
    Kirigami.Theme.colorSet: Kirigami.Theme.View
    flags: Qt.FramelessWindowHint
    color: (BigscreenShell.Settings.keepHomeScreenVisibleInQuickSettings && !tasksView.visible)
        ? "transparent"
        : Qt.rgba(0, 0, 0, 0.3 * sidebar.openFactor)

    function openTasks() {
        tasksView.open();
    }

    function showOverlay() {
        powerMenuPending = false;
        Bigscreen.NavigationRumble.playConfirmRumble();
        showMaximized();
        requestActivate();
        Plasmoid.emitHomeOverlayOpenedSignal();
    }

    function hideOverlay() {
        tasksView.visible = false;
        Bigscreen.NavigationRumble.playCancelRumble();
        sidebar.close();
    }

    function hideOverlayImmediately() {
        tasksView.visible = false;
        sidebar.close();
        visible = false;
        close();
    }

    onVisibleChanged: {
        if (visible) {
            sidebar.open()
        } else {
            tasksView.visible = false;
            if (_pendingScreenshot) {
                _pendingScreenshot = false;
                screenshotTimer.start();
            }
        }
    }
    onActiveChanged: {
        if (!active) {
            sidebar.close();
        }
    }

    BigscreenUI.BackHandler.onActivated: sidebar.close()

    Connections {
        target: Shortcuts

        function onToggleHomeOverlay() {
            if (window.visible) {
                sidebar.close();
            } else {
                window.showFullScreen();
            }
        }
    }

    // Delay to ensure the compositor has fully removed the overlay from the screen
    Timer {
        id: screenshotTimer
        interval: 500
        onTriggered: Bigscreen.Global.takeScreenshot()
    }

    // Hide quick settings before launching the logout greeter. Otherwise the
    // greeter opens while this overlay still owns focus, then loses focus
    // when the overlay closes and quits immediately.
    Timer {
        id: powerMenuTimer
        interval: 180
        onTriggered: {
            powerMenuPendingTimer.restart();
            if (Bigscreen.Global.launchReason === "swap") {
                Bigscreen.Global.swapSession();
            } else {
                Bigscreen.Global.promptLogoutGreeter("promptAll");
            }
        }
    }

    // Keep home focus recovery blocked long enough for the greeter to map and
    // take focus. If the user cancels in the meantime, main.qml restores home
    // focus when this clears.
    Timer {
        id: powerMenuPendingTimer
        interval: 1500
        onTriggered: window.powerMenuPending = false
    }

    // Fallback in case the sidebar somehow gets stuck
    MouseArea {
        anchors.fill: parent
        onClicked: window.hideOverlay()
    }

    HomeOverlaySidebar {
        id: sidebar

        onAboutToHide: tasksView.close()
        onClosed: window.close();

        T.Overlay.modal: Rectangle {
            color: Qt.rgba(Kirigami.Theme.backgroundColor.r, Kirigami.Theme.backgroundColor.g, Kirigami.Theme.backgroundColor.b, tasksView.visible ? (tasksView.opacity * 0.8) : 0)
        }

        contentItem: Item {
            MainColumn {
                id: mainColumn
                showTasksButton: tasksView.taskCount > 0

                anchors.top: parent.top
                anchors.bottom: parent.bottom
                anchors.left: parent.left
                width: sidebar.sidebarWidth

                Keys.onRightPressed: {
                    if (tasksView.visible) {
                        tasksView.forceActiveFocus();
                    }
                }

                onShowLauncher: {
                    window.showLauncher();
                    window.hideOverlay();
                }
                onMinimizeAllTasksRequested: {
                    window.minimizeAllTasksRequested();
                    window.hideOverlay();
                }
                onSearchRequested: {
                    window.searchRequested();
                    window.hideOverlay();
                }
                onTasksRequested: {
                    tasksView.open();
                    tasksView.forceActiveFocus();
                }
                onSettingsRequested: {
                    window.settingsRequested();
                    window.hideOverlay();
                }
                onCloseRequested: sidebar.close()
                onScreenshotRequested: window._pendingScreenshot = true
                onPowerRequested: {
                    window.powerMenuPending = true;
                    window.hideOverlayImmediately();
                    powerMenuTimer.restart();
                }
            }

            MouseArea {
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                anchors.left: mainColumn.right
                anchors.right: parent.right
                onClicked: window.hideOverlay()
            }

            TasksView {
                id: tasksView

                visible: false

                anchors.top: parent.top
                anchors.bottom: parent.bottom
                anchors.left: mainColumn.right
                anchors.right: parent.right

                onFocusTasksRequested: {
                    mainColumn.focusTasks();
                }

                onVisibleChanged: {
                    if (!visible) {
                        mainColumn.focusTasks();
                    }
                }

                onCloseHomeRequested: window.hideOverlay();
            }
        }
    }
}
