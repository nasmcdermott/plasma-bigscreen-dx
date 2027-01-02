// SPDX-FileCopyrightText: 2019 Marco Martin <mart@kde.org>
// SPDX-FileCopyrightText: 2019 Aditya Mehra <aix.m@outlook.com>
// SPDX-FileCopyrightText: 2025 Devin Lin <devin@kde.org>
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Layouts
import QtQuick.Window
import QtQuick.Controls as Controls

import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen
import org.kde.bigscreen.ui as BigscreenUI
import org.kde.plasma.workspace.keyboardlayout as Keyboards

import org.kde.plasma.bigscreen.settings

Rectangle {
    id: root

    property string currentModuleName
    property real headerHeight

    property var listView: settingsKCMMenu

    property Item rightTarget

    readonly property real horizontalMargin: Kirigami.Units.gridUnit + Kirigami.Units.largeSpacing

    // Translucent background
    color: Qt.rgba(Kirigami.Theme.backgroundColor.r, Kirigami.Theme.backgroundColor.g, Kirigami.Theme.backgroundColor.b, 0.8)

    width: Math.max(Kirigami.Units.gridUnit * 20, parent.width * 0.20)
    height: parent.height

    function clearSearch() {
        searchField.text = "";
    }

    function focusResults() {
        if (settingsKCMMenu.count === 0) {
            return;
        }
        settingsKCMMenu.currentIndex = 0;
        settingsKCMMenu.forceActiveFocus();
    }

    function searchSubtitle(data) {
        if (!data) {
            return "";
        }
        const raw = searchField.text.trim().toLowerCase();
        if (raw === "") {
            return "";
        }
        const tokens = raw.split(/\s+/).filter(Boolean);
        const keywords = (data.kcmKeywords || "").split(",").map(s => s.trim()).filter(Boolean);
        const matches = keywords.filter(keyword => {
            const lower = keyword.toLowerCase();
            return tokens.every(token => lower.includes(token));
        });
        if (matches.length > 0) {
            return matches.slice(0, 3).join(" · ");
        }
        return data.kcmDescription || "";
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        // Header
        Item {
            id: settingsHeader
            Layout.fillWidth: true
            Layout.preferredHeight: root.headerHeight

            Kirigami.Heading {
                id: settingsTitle
                text: i18n("Settings")
                anchors.fill: parent

                padding: root.horizontalMargin
                verticalAlignment: Text.AlignBottom
                horizontalAlignment: Text.AlignLeft

                font.weight: Font.Light

                color: Kirigami.Theme.textColor
                fontSizeMode: Text.Fit
                minimumPixelSize: 16
                font.pixelSize: 32
            }
        }

        // Settings search
        Bigscreen.TextField {
            id: searchField
            Layout.fillWidth: true
            Layout.leftMargin: root.horizontalMargin
            Layout.rightMargin: root.horizontalMargin
            Layout.bottomMargin: Kirigami.Units.smallSpacing

            placeholderText: i18n("Search settings…")
            inputMethodHints: Qt.ImhNoPredictiveText

            KeyNavigation.right: root.rightTarget

            onTextChanged: KcmsListModel.searchQuery = text

            onActiveFocusChanged: {
                if (Keyboards.KWinVirtualKeyboard.available) {
                    Keyboards.KWinVirtualKeyboard.mode = activeFocus
                        ? Keyboards.KWinVirtualKeyboard.AnyInput
                        : Keyboards.KWinVirtualKeyboard.Never;
                }
            }

            Keys.onDownPressed: (event) => {
                root.focusResults();
                event.accepted = true;
            }
            Keys.onReturnPressed: (event) => {
                root.focusResults();
                event.accepted = true;
            }
            Keys.onEscapePressed: (event) => {
                if (text !== "") {
                    text = "";
                } else {
                    settingsKCMMenu.forceActiveFocus();
                }
                event.accepted = true;
            }
        }

        // Settings module list, grouped by category
        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

            ListView {
                id: settingsKCMMenu
                anchors.fill: parent

                leftMargin: root.horizontalMargin
                rightMargin: root.horizontalMargin
                topMargin: Kirigami.Units.largeSpacing
                bottomMargin: Kirigami.Units.largeSpacing

                model: KcmsListModel
                spacing: Kirigami.Units.largeSpacing
                keyNavigationEnabled: false
                boundsBehavior: Flickable.StopAtBounds

                KeyNavigation.right: root.rightTarget

                Keys.priority: Keys.BeforeItem
                Keys.onPressed: (event) => {
                    if (event.key === Qt.Key_Up) {
                        if (settingsKCMMenu.currentIndex <= 0) {
                            searchField.forceActiveFocus();
                        } else {
                            settingsKCMMenu.decrementCurrentIndex();
                        }
                        event.accepted = true;
                    } else if (event.key === Qt.Key_Down) {
                        if (settingsKCMMenu.currentIndex < settingsKCMMenu.count - 1) {
                            settingsKCMMenu.incrementCurrentIndex();
                        }
                        event.accepted = true;
                    } else if (event.key === Qt.Key_Return || event.key === Qt.Key_Enter) {
                        if (settingsKCMMenu.currentItem) {
                            settingsKCMMenu.currentItem.open();
                        }
                        event.accepted = true;
                    }
                }

                section.property: KcmsListModel.showCategories ? "kcmCategoryName" : ""
                section.delegate: Item {
                    id: sectionRoot
                    required property string section

                    width: settingsKCMMenu.width - settingsKCMMenu.leftMargin - settingsKCMMenu.rightMargin
                    height: sectionHeading.implicitHeight + Kirigami.Units.smallSpacing

                    Kirigami.Heading {
                        id: sectionHeading
                        anchors.left: parent.left
                        anchors.bottom: parent.bottom
                        text: sectionRoot.section
                        level: 5
                        font.weight: Font.DemiBold
                        opacity: 0.65
                    }
                }

                onCurrentItemChanged: {
                    Bigscreen.NavigationSoundEffects.playMovingSound();
                    Bigscreen.NavigationRumble.playNavigationRumble();
                }

                Bigscreen.Dialog {
                    id: desktopSettingsDialog
                    title: i18n("Open desktop settings?")
                    standardButtons: Bigscreen.Dialog.Ok | Bigscreen.Dialog.Cancel

                    contentItem: Controls.Label {
                        font.pixelSize: Bigscreen.Units.defaultFontPixelSize
                        text: i18n("The desktop settings application does not support key navigation, a mouse may be required. However, it contains extra settings that may be useful.")
                        wrapMode: Text.Wrap
                    }

                    onAccepted: SettingsApp.openDesktopSettings();
                }

                delegate: SidebarDelegate {
                    id: kcmButton
                    property var modelData: typeof model !== "undefined" ? model : null

                    width: settingsKCMMenu.width - settingsKCMMenu.leftMargin - settingsKCMMenu.rightMargin
                    subtitle: searchField.text.trim() === "" ? "" : root.searchSubtitle(modelData)

                    BigscreenUI.EnterKeyHandler.enabled: true
                    onClicked: {
                        open();
                        Bigscreen.NavigationRumble.playConfirmRumble();
                    }

                    function open() {
                        if (modelData.kcmId === "open-desktop-settings") {
                            // Custom "fake" KCM to open the desktop settings
                            desktopSettingsDialog.open();
                            return;
                        }

                        openModule(modelData.kcmId, searchField.text);
                    }

                    // Need a timer for listview to propagate model changes, otherwise the last kcm (ex. Wi-Fi) doesn't get selected
                    Timer {
                        id: indexChangeTimer
                        interval: 1
                        repeat: false
                        onTriggered: {
                            if (modelData.kcmId === currentModuleName) {
                                settingsKCMMenu.currentIndex = model.index;
                            }
                        }
                    }

                    Component.onCompleted: indexChangeTimer.restart();
                    Connections {
                        target: root
                        function onCurrentModuleNameChanged() {
                            indexChangeTimer.restart();
                        }
                    }

                    name: modelData.kcmName
                    iconName: modelData.kcmIconName
                    selected: modelData.kcmId === currentModuleName
                }
            }

            Controls.Label {
                anchors.centerIn: parent
                width: parent.width - root.horizontalMargin * 2
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
                visible: settingsKCMMenu.count === 0
                text: searchField.text.trim() === ""
                    ? i18n("No settings available")
                    : i18n("No settings found")
                color: Kirigami.Theme.textColor
                opacity: 0.65
            }
        }
    }
}
