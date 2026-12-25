// SPDX-FileCopyrightText: 2026 Bigscreen DX Agent <agent@plasma-bigscreen-dx.local>
// SPDX-License-Identifier: GPL-2.0-or-later

// Embedded panel of the app quick-settings drawer: custom hero/logo image
// URLs for apps that have no SteamGridDB entry (or better art found
// elsewhere). Replaces the actions list in the same drawer — never a
// second stacked overlay. Back/Escape returns to the actions list.

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as Controls

import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen
import org.kde.bigscreen.ui as BigscreenUI
import org.kde.plasma.workspace.keyboardlayout as Keyboards
import org.kde.plasma.plasmoid

Item {
    id: root

    property var heroApi: null
    property string storageId: ""
    property string title: ""

    signal backRequested()

    function begin(storageId: string, title: string) {
        root.storageId = storageId;
        root.title = title;
        const o = heroApi ? heroApi.appOverride(storageId) : null;
        heroUrlField.text = (o && o.hero) || "";
        logoUrlField.text = (o && o.logo) || "";
        tileUrlField.text = (o && o.tile) || "";
        portraitUrlField.text = (o && o.tilePortrait) || "";
        // Focus the Save button, NOT a text field: a focused text field
        // raises the OSK, whose input-method layer eats Escape and the
        // arrow keys — leaving keyboard/remote users with no way out.
        // Fields are one arrow press away; the OSK rises deliberately.
        Qt.callLater(function() {
            saveButton.forceActiveFocus();
        });
    }

    function save() {
        if (heroApi) {
            // Empty fields mean "no override" so app-provided manifest art
            // (or SGDB) still resolves; omit them instead of persisting "".
            heroApi.setAppOverride(root.storageId, root.title, {
                hero: heroUrlField.text.trim() || undefined,
                logo: logoUrlField.text.trim() || undefined,
                tile: tileUrlField.text.trim() || undefined,
                tilePortrait: portraitUrlField.text.trim() || undefined
            });
            Plasmoid.showOSD(i18n("Updated images for %1", root.title), "edit-image");
        }
        backRequested();
    }

    // Back returns to the actions list; only while this panel is showing
    BigscreenUI.BackHandler.enabled: root.visible
    BigscreenUI.BackHandler.onActivated: root.backRequested()

    ColumnLayout {
        anchors.fill: parent

        Controls.Label {
            text: i18n("Hero Image URL")
            color: "white"
        }
        Controls.TextField {
            id: heroUrlField
            Layout.fillWidth: true
            placeholderText: i18n("https://… or file:///… (leave empty to disable)")
            onActiveFocusChanged: {
                if (!Keyboards.KWinVirtualKeyboard.available) {
                    return;
                }
                Keyboards.KWinVirtualKeyboard.mode = activeFocus
                    ? Keyboards.KWinVirtualKeyboard.AnyInput
                    : Keyboards.KWinVirtualKeyboard.Never;
            }
            Keys.onEscapePressed: (event) => { root.backRequested(); event.accepted = true; }
            Keys.onBackPressed: (event) => { root.backRequested(); event.accepted = true; }
            Keys.onDownPressed: (event) => { logoUrlField.forceActiveFocus(); event.accepted = true; }
            KeyNavigation.down: logoUrlField
        }

        Controls.Label {
            text: i18n("Logo URL")
            color: "white"
        }
        Controls.TextField {
            id: logoUrlField
            Layout.fillWidth: true
            placeholderText: i18n("https://… or file:///…")
            onActiveFocusChanged: {
                if (!Keyboards.KWinVirtualKeyboard.available) {
                    return;
                }
                Keyboards.KWinVirtualKeyboard.mode = activeFocus
                    ? Keyboards.KWinVirtualKeyboard.AnyInput
                    : Keyboards.KWinVirtualKeyboard.Never;
            }
            Keys.onEscapePressed: (event) => { root.backRequested(); event.accepted = true; }
            Keys.onBackPressed: (event) => { root.backRequested(); event.accepted = true; }
            Keys.onUpPressed: (event) => { heroUrlField.forceActiveFocus(); event.accepted = true; }
            Keys.onDownPressed: (event) => { tileUrlField.forceActiveFocus(); event.accepted = true; }
            KeyNavigation.up: heroUrlField
            KeyNavigation.down: tileUrlField

        }

        Controls.Label {
            text: i18n("App Tile Artwork URL")
            color: "white"
        }
        Controls.TextField {
            id: tileUrlField
            Layout.fillWidth: true
            placeholderText: i18n("https://… or file:///… (wide art; leave empty for SGDB)")
            onActiveFocusChanged: {
                if (!Keyboards.KWinVirtualKeyboard.available) {
                    return;
                }
                Keyboards.KWinVirtualKeyboard.mode = activeFocus
                    ? Keyboards.KWinVirtualKeyboard.AnyInput
                    : Keyboards.KWinVirtualKeyboard.Never;
            }
            Keys.onEscapePressed: (event) => { root.backRequested(); event.accepted = true; }
            Keys.onBackPressed: (event) => { root.backRequested(); event.accepted = true; }
            Keys.onUpPressed: (event) => { logoUrlField.forceActiveFocus(); event.accepted = true; }
            Keys.onDownPressed: (event) => { portraitUrlField.forceActiveFocus(); event.accepted = true; }
            KeyNavigation.up: logoUrlField
            KeyNavigation.down: portraitUrlField
        }

        Controls.Label {
            text: i18n("App Tile Artwork URL (Portrait)")
            color: "white"
        }
        Controls.TextField {
            id: portraitUrlField
            Layout.fillWidth: true
            placeholderText: i18n("https://… or file:///… (tall art; optional)")
            onActiveFocusChanged: {
                if (!Keyboards.KWinVirtualKeyboard.available) {
                    return;
                }
                Keyboards.KWinVirtualKeyboard.mode = activeFocus
                    ? Keyboards.KWinVirtualKeyboard.AnyInput
                    : Keyboards.KWinVirtualKeyboard.Never;
            }
            Keys.onEscapePressed: (event) => { root.backRequested(); event.accepted = true; }
            Keys.onBackPressed: (event) => { root.backRequested(); event.accepted = true; }
            Keys.onUpPressed: (event) => { tileUrlField.forceActiveFocus(); event.accepted = true; }
            Keys.onDownPressed: (event) => { saveButton.forceActiveFocus(); event.accepted = true; }
            KeyNavigation.up: tileUrlField
            KeyNavigation.down: saveButton
        }

        Item { Layout.fillHeight: true }

        Bigscreen.ButtonDelegate {
            id: saveButton
            objectName: "saveImages"
            width: parent.width
            text: i18n("Save Images")
            icon.name: "dialog-ok-apply"
            Keys.onUpPressed: (event) => { portraitUrlField.forceActiveFocus(); event.accepted = true; }
            Keys.onDownPressed: (event) => { resetButton.forceActiveFocus(); event.accepted = true; }
            KeyNavigation.up: portraitUrlField
            KeyNavigation.down: resetButton
            Keys.onEscapePressed: (event) => { root.backRequested(); event.accepted = true; }
            Keys.onBackPressed: (event) => { root.backRequested(); event.accepted = true; }
            onClicked: root.save()
        }
        Bigscreen.ButtonDelegate {
            id: resetButton
            objectName: "resetImages"
            width: parent.width
            text: i18n("Reset to Default")
            icon.name: "edit-undo"
            Keys.onUpPressed: (event) => { saveButton.forceActiveFocus(); event.accepted = true; }
            Keys.onDownPressed: (event) => { backButton.forceActiveFocus(); event.accepted = true; }
            KeyNavigation.up: saveButton
            KeyNavigation.down: backButton
            Keys.onEscapePressed: (event) => { root.backRequested(); event.accepted = true; }
            Keys.onBackPressed: (event) => { root.backRequested(); event.accepted = true; }
            onClicked: {
                if (heroApi) {
                    heroApi.setAppOverride(root.storageId, root.title, {
                        sgdb: undefined,
                        hero: undefined,
                        logo: undefined,
                        tile: undefined,
                        tilePortrait: undefined
                    });
                }
                backRequested();
            }
        }

        Bigscreen.ButtonDelegate {
            id: backButton
            objectName: "backToActions"
            width: parent.width
            text: i18n("Back to App Options")
            icon.name: "go-previous"
            Keys.onUpPressed: (event) => { resetButton.forceActiveFocus(); event.accepted = true; }
            KeyNavigation.up: resetButton
            onClicked: root.backRequested()
        }
    }
}
