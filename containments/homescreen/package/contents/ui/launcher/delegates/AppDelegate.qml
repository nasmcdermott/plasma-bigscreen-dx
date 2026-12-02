/*
    SPDX-FileCopyrightText: 2019 Aditya Mehra <aix.m@outlook.com>
    SPDX-FileCopyrightText: 2019 Marco Martin <mart@kde.org>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

import QtQuick
import org.kde.bigscreen as Bigscreen
import org.kde.kirigami as Kirigami
import org.kde.plasma.private.nanoshell as NanoShell
import org.kde.plasma.plasmoid

IconDelegate {
    id: delegate
    property string applicationStorageId: modelData ? modelData.ApplicationStorageIdRole : ""
    property var launchApplication: function() {
        Plasmoid.applicationListModel.runApplication(delegate.applicationStorageId);
    }
    // Parental gate plumbing, set by the row instantiating this delegate:
    // launchGate(storageId, name, proceed) — shows the PIN pad when locked.
    property var launchGate: null
    // gateIsLocked(storageId): provided by the instantiating view (LauncherMenu's
    // isLocked through the row wiring) so lock-matching logic stays in one place.
    property var gateIsLocked: null
    function lockCheck(storageId) {
        const check = delegate.gateIsLocked;
        if (check) return check(storageId);
        const locks = Plasmoid.configuration.lockedApps ?? [];
        const bare = String(storageId).replace(/^applications:/, "");
        for (const l of locks) {
            if (String(l).replace(/^applications:/, "") === bare) return true;
        }
        return false;
    }

    readonly property bool parentallyLocked: {
        return applicationStorageId.length > 0 ? delegate.lockCheck(applicationStorageId) : false;
    }

    function doLaunch() {
        if (Plasmoid.applicationListModel.isApplicationRunning(delegate.applicationStorageId)) {
            Plasmoid.applicationListModel.maximizeApplication(delegate.applicationStorageId);
        } else {
            Plasmoid.showAppLaunchScreen(delegate.text, delegate.icon.name.length > 0 ? delegate.icon.name : model.decoration);
            delegate.launchApplication();
        }
    }

    // Optional SteamGridDB horizontal-grid art (custom URL wins per app);
    // empty means the usual icon shows.
    property var heroApi: null
    artwork: delegate.heroApi
        ? delegate.heroApi.tileArtFor(delegate.applicationStorageId, delegate.text)
        : ""

    icon.name: modelData ? modelData.ApplicationIconRole : ""
    text: modelData ? modelData.ApplicationNameRole : ""
    subtitle: modelData ? (modelData.ApplicationCommentRole ?? "") : ""
    useIconColors: Plasmoid.configuration.coloredTiles

    onClicked: {
        Bigscreen.NavigationSoundEffects.playClickedSound();
        Bigscreen.NavigationRumble.playConfirmRumble();
        if (delegate.parentallyLocked && delegate.launchGate) {
            delegate.launchGate(delegate.applicationStorageId, delegate.text, delegate.doLaunch);
        } else {
            delegate.doLaunch();
        }
    }
}
