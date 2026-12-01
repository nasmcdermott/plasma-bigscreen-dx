// SPDX-FileCopyrightText: 2026 Bigscreen DX Agent <agent@plasma-bigscreen-dx.local>
// SPDX-License-Identifier: GPL-2.0-or-later

// Quick-settings dialog: set custom hero/logo image URLs for an app that
// has no SteamGridDB entry (or just better art you found yourself).

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as Controls

import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen
import org.kde.plasma.workspace.keyboardlayout as Keyboards
import org.kde.plasma.plasmoid

Bigscreen.SidebarOverlay {
    id: root

    property var heroApi: null
    property string storageId: ""
    property string title: ""

    function openFor(storageId: string, title: string) {
        root.storageId = storageId;
        root.title = title;
        const o = heroApi ? heroApi.appOverride(storageId) : null;
        heroUrlField.text = (o && o.hero) || "";
        logoUrlField.text = (o && o.logo) || "";
        open();
        // Focus after open() so the overlay is visible when the OSK rises
        heroUrlField.forceActiveFocus();
    }

    function save() {
        if (heroApi) {
            heroApi.setAppOverride(root.storageId, root.title, {
                hero: heroUrlField.text.trim(),
                logo: logoUrlField.text.trim()
            });
            Plasmoid.showOSD(i18n("Updated images for %1", root.title), "edit-image");
        }
        close();
    }

    Bigscreen.BackHandler.enabled: true
    Bigscreen.BackHandler.onActivated: root.close()

    openFocusItem: heroUrlField

    header: Bigscreen.SidebarOverlayHeader {
        title: i18n("Customize Images")
        subtitle: root.title
    }

    content: ColumnLayout {
        width: root.width - Kirigami.Units.gridUnit * 2

        Controls.Label {
            text: i18n("Hero Image URL")
            color: "white"
        }
        Controls.TextField {
            id: heroUrlField
            Layout.fillWidth: true
            placeholderText: i18n("https://…  (leave empty to disable)")
            onActiveFocusChanged: {
                if (!Keyboards.KWinVirtualKeyboard.available) {
                    return;
                }
                Keyboards.KWinVirtualKeyboard.mode = activeFocus
                    ? Keyboards.KWinVirtualKeyboard.AnyInput
                    : Keyboards.KWinVirtualKeyboard.Never;
            }
            KeyNavigation.down: logoUrlField
        }

        Controls.Label {
            text: i18n("Logo URL")
            color: "white"
        }
        Controls.TextField {
            id: logoUrlField
            Layout.fillWidth: true
            placeholderText: i18n("https://…")
            onActiveFocusChanged: {
                if (!Keyboards.KWinVirtualKeyboard.available) {
                    return;
                }
                Keyboards.KWinVirtualKeyboard.mode = activeFocus
                    ? Keyboards.KWinVirtualKeyboard.AnyInput
                    : Keyboards.KWinVirtualKeyboard.Never;
            }
            KeyNavigation.up: heroUrlField
            KeyNavigation.down: saveButton
        }

        Item { Layout.fillHeight: true }

        Bigscreen.ButtonDelegate {
            id: saveButton
            width: parent.width
            text: i18n("Save Images")
            icon.name: "dialog-ok-apply"
            KeyNavigation.up: logoUrlField
            KeyNavigation.down: resetButton
            onClicked: root.save()
        }
        Bigscreen.ButtonDelegate {
            id: resetButton
            width: parent.width
            text: i18n("Reset to Default")
            icon.name: "edit-undo"
            KeyNavigation.up: saveButton
            onClicked: {
                if (heroApi) {
                    heroApi.setAppOverride(root.storageId, root.title, { hero: "", logo: "" });
                }
                close();
            }
        }
    }
}
