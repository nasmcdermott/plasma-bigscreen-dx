/*
    SPDX-FileCopyrightText: 2019 Aditya Mehra <aix.m@outlook.com>
    SPDX-FileCopyrightText: 2019 Marco Martin <mart@kde.org>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import org.kde.bigscreen as Bigscreen
import org.kde.kirigami as Kirigami
import org.kde.plasma.plasmoid

IconDelegate {
    id: delegate
    useIconColors: Plasmoid.configuration.coloredTiles

    // Parental gate plumbing (set by FavsMover from LauncherHome):
    // launchGate(storageId, name, proceed) — shows the PIN pad when locked.
    property var launchGate: null
    // gateIsLocked(storageId): provided by the instantiating view (see FavsMover).
    property var gateIsLocked: null
    // HomeHero interface from FavsMover: tileArtFor(storageId, title)
    property var heroApi: null
    artwork: (delegate.heroApi && parent.modelData)
        ? delegate.heroApi.tileArtFor(parent.modelData.ApplicationStorageIdRole ?? "",
                                      parent.modelData.ApplicationNameRole ?? delegate.text)
        : ""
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
        const storageId = parent.modelData ? parent.modelData.ApplicationStorageIdRole : "";
        return storageId.length > 0 ? delegate.lockCheck(storageId) : false;
    }

    function doLaunch() {
        if (Plasmoid.applicationListModel.isApplicationRunning(parent.modelData.ApplicationStorageIdRole)) {
            Plasmoid.applicationListModel.maximizeApplication(parent.modelData.ApplicationStorageIdRole);
        } else {
            Plasmoid.showAppLaunchScreen(delegate.text, delegate.icon.name.length > 0 ? delegate.icon.name : model.decoration);
            Plasmoid.applicationListModel.runApplication(parent.modelData.ApplicationStorageIdRole);
        }
    }

    icon.name: parent.modelData.ApplicationIconRole
    text: parent.modelData ? parent.modelData.ApplicationNameRole : ""
    subtitle: parent.modelData ? (parent.modelData.ApplicationCommentRole ?? "") : ""

    onClicked: {
        Bigscreen.NavigationSoundEffects.playClickedSound();
        Bigscreen.NavigationRumble.playConfirmRumble();
        const storageId = parent.modelData.ApplicationStorageIdRole;
        if (delegate.parentallyLocked && delegate.launchGate) {
            delegate.launchGate(storageId, delegate.text, delegate.doLaunch);
        } else {
            delegate.doLaunch();
        }
    }
}
