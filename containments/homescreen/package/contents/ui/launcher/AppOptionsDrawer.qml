// SPDX-FileCopyrightText: 2026 Devin Lin <devin@kde.org>
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as QQC2

import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen
import org.kde.bigscreen.ui as BigscreenUI
import org.kde.plasma.plasmoid
import org.kde.private.biglauncher

Bigscreen.SidebarOverlay {
    id: root

    property string storageId
    property string name
    property string iconName
    property string description
    property bool running: false

    // Whether the app can be moved (favorites row)
    property bool canMove: false

    // Drawer content: "actions" list or the embedded "customize" panel —
    // one overlay, swapped content; never a second stacked popup.
    property string mode: "actions"

    signal moveRequested()

    readonly property bool favorite: favoriteIds.includes(storageId)
    property var favoriteIds: []

    // HomeHero API for per-app SGDB overrides (set by LauncherMenu)
    property var heroApi: null
    property int overrideEpoch: 0

    // Parental PIN pad (set by LauncherMenu) — locking an app without a
    // configured PIN opens the create flow first.
    property var pinPad: null

    readonly property bool parentallyLocked: {
        const locks = Plasmoid.configuration.lockedApps;
        return storageId.length > 0 && locks ? locks.includes(storageId) : false;
    }

    readonly property var currentOverride: {
        overrideEpoch; // recompute when overrides change
        return heroApi ? heroApi.appOverride(storageId) : null;
    }

    // Input is ignored until the select button that opened the drawer is let go so that holding it doesn't also choose the first action
    property bool armed: false

    property Item restoreFocusItem

    function restoreFocus() {
        if (restoreFocusItem) {
            restoreFocusItem.forceActiveFocus();
            restoreFocusItem = null;
        }
    }

    onClosed: restoreFocus()

    // app: { storageId, name, iconName, description, running, canMove }
    function openFor(app, focusItem) {
        restoreFocusItem = focusItem ?? null;
        storageId = app.storageId ?? "";
        name = app.name ?? "";
        iconName = app.iconName || (Plasmoid.applicationListModel.itemMapForStorageId(storageId).icon ?? "");
        description = app.description ?? "";
        running = app.running ?? false;
        canMove = app.canMove ?? false;

        const ids = [];
        const favs = Plasmoid.favsListModel;
        if (favs) {
            for (let i = 0; i < favs.count; ++i) {
                ids.push(favs.itemMap(i).storageId);
            }
        }
        favoriteIds = ids;

        armed = false;
        armTimer.restart();
        mode = "actions";
        actionList.currentIndex = 0;
        open();
    }

    function trigger(action: string) {
        if (!armed) {
            return;
        }
        if (action === "customizeImages") {
            Bigscreen.NavigationSoundEffects.playClickedSound();
            Bigscreen.NavigationRumble.playConfirmRumble();
            mode = "customize";
            imagesPanel.begin(root.storageId, root.name);
            return;
        }
        Bigscreen.NavigationSoundEffects.playClickedSound();
        Bigscreen.NavigationRumble.playConfirmRumble();
        close();
        // Give focus back first, since some actions move it again
        restoreFocus();

        switch (action) {
        case "move":
            root.moveRequested();
            break;
        case "addFavorite":
            FavsManager.addFav(Plasmoid.applicationListModel.itemMapForStorageId(root.storageId));
            Plasmoid.showOSD(i18n("Added %1 to Favorites", root.name), "starred-symbolic");
            break;
        case "removeFavorite":
            removeFavorite();
            Plasmoid.showOSD(i18n("Removed %1 from Favorites", root.name), "non-starred-symbolic");
            break;
        case "hide":
            removeFavorite();
            Plasmoid.applicationListModel.setApplicationBlocklisted(root.storageId, true);
            Plasmoid.showOSD(i18n("%1 hidden. Show it again from Edit Home Screen.", root.name), "view-hidden-symbolic");
            break;
        case "toggleSgdb":
            if (root.heroApi) {
                const enabledNow = root.heroApi.sgdbEnabledForApp(root.storageId);
                root.heroApi.setAppOverride(root.storageId, root.name, { sgdb: !enabledNow });
                Plasmoid.showOSD(enabledNow
                    ? i18n("SteamGridDB images disabled for %1", root.name)
                    : i18n("SteamGridDB images enabled for %1", root.name),
                    enabledNow ? "view-hidden" : "view-visible");
            }
            break;
        case "changePin": {
            // With a PIN already set: prove the current PIN, then the pad
            // flips to the create flow for the new one. With no PIN yet
            // (verify would fail against nothing), go straight to create.
            if (root.pinPad) {
                if (ParentalControl.pinConfigured) {
                    root.pinPad.requestVerify(root.name, function() {
                        root.pinPad.requestCreate();
                    });
                } else {
                    root.pinPad.requestCreate();
                }
            }
            break;
        }
        case "toggleLock": {
            // Removing the lock is a privileged action: the PIN must be
            // entered first, else anyone could unlock from long-press.
            if (root.parentallyLocked) {
                if (root.pinPad) {
                    root.pinPad.requestVerify(root.name, function() {
                        const locks = (Plasmoid.configuration.lockedApps ?? [])
                            .filter(id => id !== root.storageId);
                        Plasmoid.configuration.lockedApps = locks;
                        Plasmoid.showOSD(i18n("%1 unlocked", root.name), "password-show-on");
                    });
                }
                break;
            }
            // Locking is a privileged action too (and there is no PIN yet:
            // the create flow must finish first, otherwise a lock with no
            // gate is fake). Verify-run create already handles the no-PIN
            // case through the same pad.
            const doLock = function() {
                const locks = (Plasmoid.configuration.lockedApps ?? [])
                    .filter(id => id !== root.storageId);
                locks.push(root.storageId);
                Plasmoid.configuration.lockedApps = locks;
                Plasmoid.showOSD(i18n("%1 locked — PIN required to open", root.name), "object-password");
            };
            if (!ParentalControl.pinConfigured) {
                if (root.pinPad) {
                    root.pinPad.requestCreate();
                    Plasmoid.showOSD(i18n("Create the PIN, then lock %1", root.name), "object-password");
                }
                break;
            }
            if (root.pinPad) {
                root.pinPad.requestVerify(root.name, doLock);
            } else {
                doLock();  // no pad wired: fall back to direct lock
            }
            break;
        }
        }
    }

    function removeFavorite() {
        const favs = Plasmoid.favsListModel;
        for (let i = 0; i < favs.count; ++i) {
            const fav = favs.itemMap(i);
            if (fav.storageId === root.storageId) {
                FavsManager.removeFav(fav);
                return;
            }
        }
    }

    readonly property var actions: {
        const list = [];
        if (root.canMove) {
            list.push({ action: "move", text: i18n("Move"), icon: "transform-move-horizontal" });
        }
        list.push(root.favorite
            ? { action: "removeFavorite", text: i18n("Remove from Favorites"), description: "", icon: "non-starred-symbolic" }
            : { action: "addFavorite", text: i18n("Add to Favorites"), icon: "starred-symbolic" });
        list.push({ action: "hide", text: i18n("Hide from Homescreen"), icon: "view-hidden-symbolic" });
        if (ParentalControl.pinConfigured) {
            list.push({ action: "changePin", text: i18n("Change PIN\u2026"), icon: "password-change" });
        }
        list.push(root.parentallyLocked
            ? { action: "toggleLock", text: i18n("Remove PIN Lock"), icon: "password-show-on" }
            : { action: "toggleLock", text: i18n("Require PIN to Open"), icon: "object-password" });
        const sgdbEnabled = root.heroApi ? root.heroApi.sgdbEnabledForApp(root.storageId) : true;
        list.push(sgdbEnabled
            ? { action: "toggleSgdb", text: i18n("Disable SGDB Images"), icon: "image-missing" }
            : { action: "toggleSgdb", text: i18n("Enable SGDB Images"), icon: "view-visible" });
        list.push({ action: "customizeImages", text: i18n("Customize Images..."), icon: "edit-image" });
        return list;
    }

    Timer {
        id: armTimer
        interval: 1000
        onTriggered: root.armed = true
    }

    // Back closes the drawer only from the actions list; in customize
    // mode this handler is disabled and the panel's own Back handler
    // returns to the actions list instead.
    BigscreenUI.BackHandler.enabled: root.visible && root.mode === "actions"

    openFocusItem: actionList

    header: Bigscreen.SidebarOverlayHeader {
        iconSource: root.iconName
        title: root.name
        subtitle: root.running ? i18n("Running") : root.description
    }

    content: Item {
        ListView {
            id: actionList
            anchors.fill: parent
            visible: root.mode === "actions"
            keyNavigationEnabled: true
            spacing: Kirigami.Units.smallSpacing
            clip: true
            model: root.actions

            Keys.onReleased: (event) => {
                if ((event.key === Qt.Key_Return || event.key === Qt.Key_Enter) && !event.isAutoRepeat) {
                    root.armed = true;
                }
            }

            delegate: Bigscreen.ButtonDelegate {
                required property var modelData

                width: actionList.width
                text: modelData.text
                icon.name: modelData.icon

                onClicked: root.trigger(modelData.action)
            }
        }

        AppImagesDialog {
            id: imagesPanel
            anchors.fill: parent
            visible: root.mode === "customize"
            heroApi: root.heroApi

            onBackRequested: {
                root.mode = "actions";
                actionList.forceActiveFocus();
            }
        }
    }
}
