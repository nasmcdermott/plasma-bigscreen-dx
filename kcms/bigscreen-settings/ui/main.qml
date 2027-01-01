/*
    SPDX-FileCopyrightText: 2020 Aditya Mehra <aix.m@outlook.com>
    SPDX-FileCopyrightText: 2025 Devin Lin <devin@kde.org>

    SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL

*/

import QtQuick
import QtQuick.Layouts
import QtQuick.Window
import QtQuick.Controls as QQC2

import org.kde.plasma.core as PlasmaCore
import org.kde.kirigami as Kirigami
import org.kde.kcmutils as KCM
import org.kde.bigscreen as Bigscreen
import org.kde.bigscreen.shell as BigscreenShell

Bigscreen.ScrollablePage {
    id: root

    title: i18n("System")
    background: null

    leftPadding: Kirigami.Units.smallSpacing
    topPadding: Kirigami.Units.smallSpacing
    rightPadding: Kirigami.Units.smallSpacing
    bottomPadding: Kirigami.Units.smallSpacing

    property Item openOnFocusChanged: coloredTileDelegate

    onActiveFocusChanged: {
        if (activeFocus) {
            openOnFocusChanged.forceActiveFocus();
            openOnFocusChanged = coloredTileDelegate
        }
    }

    ColumnLayout {
        // Since ScrollablePage's scrollview eats up the propagation of the left event to root, manually set it here
        KeyNavigation.left: root.KeyNavigation.left
        spacing: 0

        QQC2.Label {
            text: i18n("Homescreen Appearance")
            font.pixelSize: Bigscreen.Units.headingFontPixelSize

            Layout.topMargin: Kirigami.Units.gridUnit
            Layout.bottomMargin: Kirigami.Units.gridUnit
        }

        Bigscreen.SwitchDelegate {
            id: coloredTileDelegate

            raisedBackground: true
            checked: kcm.useColoredTiles() ? 1 : 0
            text: i18n("Colored tiles")
            description: i18n("Tile backgrounds will be colored based on the app's icon")

            KeyNavigation.down: wallpaperBlurDelegate

            onCheckedChanged: kcm.setUseColoredTiles(checked);
        }

        Bigscreen.SwitchDelegate {
            id: wallpaperBlurDelegate

            raisedBackground: true
            checked: kcm.useWallpaperBlur() ? 1 : 0
            text: i18n("Wallpaper blur")
            description: i18n("Apply a blur effect to the wallpaper on the homescreen")

            KeyNavigation.down: heroGradientsDelegate

            onCheckedChanged: kcm.setUseWallpaperBlur(checked);
        }

        Bigscreen.SwitchDelegate {
            id: heroGradientsDelegate

            raisedBackground: true
            checked: kcm.useHeroGradients() ? 1 : 0
            text: i18n("Hero gradients")
            description: i18n("Show extra dark gradients along the left and bottom of hero artwork")

            KeyNavigation.down: colorSchemeButton

            onCheckedChanged: kcm.setUseHeroGradients(checked);
        }

        QQC2.Label {
            text: i18n("Customization")
            font.pixelSize: Bigscreen.Units.headingFontPixelSize

            Layout.topMargin: Kirigami.Units.gridUnit
            Layout.bottomMargin: Kirigami.Units.gridUnit
        }

        Bigscreen.ButtonDelegate {
            id: colorSchemeButton
            raisedBackground: true

            KeyNavigation.down: accentColorButton

            text: i18n("Color scheme")
            description: i18n("Set the system colors")

            onClicked: {
                colorSchemeSidebar.open();
                openOnFocusChanged = colorSchemeButton;
            }
        }

        Bigscreen.ButtonDelegate {
            id: accentColorButton
            raisedBackground: true
            KeyNavigation.down: iconThemeButton

            text: i18n("Accent color")
            description: i18n("Choose the highlight color used across the interface")

            onClicked: {
                accentColorSidebar.open();
                openOnFocusChanged = accentColorButton;
            }
        }

        Bigscreen.ButtonDelegate {
            id: iconThemeButton
            raisedBackground: true
            KeyNavigation.down: plasmaStyleButton

            text: i18n("Icon theme")
            description: i18n("Choose the icon set used by applications and the shell")

            onClicked: {
                iconThemeSidebar.open();
                openOnFocusChanged = iconThemeButton;
            }
        }

        Bigscreen.ButtonDelegate {
            id: plasmaStyleButton
            raisedBackground: true
            KeyNavigation.down: cursorThemeButton

            text: i18n("Plasma style")
            description: i18n("Choose the Plasma widget and panel style")

            onClicked: {
                plasmaStyleSidebar.open();
                openOnFocusChanged = plasmaStyleButton;
            }
        }

        Bigscreen.ButtonDelegate {
            id: cursorThemeButton
            raisedBackground: true
            KeyNavigation.down: clockSizeDelegate

            text: i18n("Cursor theme")
            description: i18n("Choose the mouse pointer style")

            onClicked: {
                cursorThemeSidebar.open();
                openOnFocusChanged = cursorThemeButton;
            }
        }

        QQC2.Label {
            text: i18n("Clock")
            font.pixelSize: Bigscreen.Units.headingFontPixelSize

            Layout.topMargin: Kirigami.Units.gridUnit
            Layout.bottomMargin: Kirigami.Units.gridUnit
        }

        Bigscreen.ComboBoxDelegate {
            id: clockSizeDelegate

            // Percent values matching the homescreen's clockScale option;
            // 100 % is the stock size.
            readonly property var scaleValues: [85, 100, 115, 130]

            text: i18n("Clock size")
            model: [
                i18n("Compact"),
                i18n("Normal"),
                i18n("Large"),
                i18n("Extra large")
            ]

            KeyNavigation.down: clockWeightDelegate

            function updateIndex() {
                const index = scaleValues.indexOf(kcm.clockScale());
                currentIndex = index >= 0 ? index : 1;
            }

            Component.onCompleted: updateIndex()

            onActivated: {
                kcm.setClockScale(scaleValues[currentIndex]);
            }

            onDialogOpened: {
                openOnFocusChanged = clockSizeDelegate;
            }
        }

        Bigscreen.ComboBoxDelegate {
            id: clockWeightDelegate

            readonly property var weightValues: [300, 400, 500, 600, 700, 800]

            text: i18n("Clock thickness")
            model: [
                i18n("Light"),
                i18n("Regular"),
                i18n("Medium"),
                i18n("Demi-bold"),
                i18n("Bold"),
                i18n("Extra bold")
            ]

            KeyNavigation.down: clockSpacingDelegate

            function updateIndex() {
                const index = weightValues.indexOf(kcm.clockWeight());
                currentIndex = index >= 0 ? index : 0;
            }

            Component.onCompleted: updateIndex()

            onActivated: kcm.setClockWeight(weightValues[currentIndex])
            onDialogOpened: openOnFocusChanged = clockWeightDelegate
        }

        Bigscreen.ComboBoxDelegate {
            id: clockSpacingDelegate

            readonly property var spacingValues: [-4, -3, -2, -1, 0, 2, 4, 6, 8]

            text: i18n("Clock letter spacing")
            model: [
                i18n("Extra tight"),
                i18n("Very tight"),
                i18n("Tight"),
                i18n("Tighter"),
                i18n("Normal"),
                i18n("Slightly wider"),
                i18n("Wider"),
                i18n("Wide"),
                i18n("Extra wide")
            ]

            KeyNavigation.down: clockShowClockDelegate

            function updateIndex() {
                const index = spacingValues.indexOf(kcm.clockLetterSpacing());
                currentIndex = index >= 0 ? index : 4;
            }

            Component.onCompleted: updateIndex()

            onActivated: kcm.setClockLetterSpacing(spacingValues[currentIndex])
            onDialogOpened: openOnFocusChanged = clockSpacingDelegate
        }

        Bigscreen.SwitchDelegate {
            id: clockShowClockDelegate

            text: i18n("Show clock")
            description: i18n("Show the time on the homescreen")
            checked: kcm.clockShowClock()

            KeyNavigation.down: clockSecondsDelegate

            onCheckedChanged: kcm.setClockShowClock(checked)
        }

        Bigscreen.SwitchDelegate {
            id: clockSecondsDelegate

            text: i18n("Show seconds")
            description: i18n("Include seconds in the homescreen clock")
            checked: kcm.clockShowSeconds()

            KeyNavigation.down: clockDateDelegate

            onCheckedChanged: kcm.setClockShowSeconds(checked)
        }

        Bigscreen.SwitchDelegate {
            id: clockDateDelegate

            text: i18n("Show date")
            description: i18n("Show the date under the homescreen clock")
            checked: kcm.clockShowDate()

            KeyNavigation.down: settingsCategoriesDelegate

            onCheckedChanged: kcm.setClockShowDate(checked)
        }

        QQC2.Label {
            text: i18n("Settings App")
            font.pixelSize: Bigscreen.Units.headingFontPixelSize

            Layout.topMargin: Kirigami.Units.gridUnit
            Layout.bottomMargin: Kirigami.Units.gridUnit
        }

        Bigscreen.SwitchDelegate {
            id: settingsCategoriesDelegate

            text: i18n("Show categories")
            description: i18n("Group settings entries under categories in the settings sidebar. When off, entries are shown in their default alphabetical order")
            checked: kcm.settingsShowCategories()

            KeyNavigation.down: settingsDefaultOrderDelegate

            onCheckedChanged: kcm.setSettingsShowCategories(checked)
        }

        Bigscreen.SwitchDelegate {
            id: settingsDefaultOrderDelegate

            text: i18n("Default entry order")
            description: i18n("Use the default alphabetical order for settings entries instead of the customized order")
            checked: kcm.settingsDefaultOrder()

            KeyNavigation.down: windowDecorationsDelegate

            onCheckedChanged: kcm.setSettingsDefaultOrder(checked)
        }

        QQC2.Label {
            text: i18n("System")
            font.pixelSize: Bigscreen.Units.headingFontPixelSize

            Layout.topMargin: Kirigami.Units.gridUnit
            Layout.bottomMargin: Kirigami.Units.gridUnit
        }

        Bigscreen.SwitchDelegate {
            id: windowDecorationsDelegate
            KeyNavigation.down: navigationSoundDelegate

            text: i18n("Window decorations")
            description: i18n("Have a window frame (minimize, maximize, close), for apps that request it")
            checked: BigscreenShell.Settings.windowDecorationsEnabled ? true : false
            onCheckedChanged: BigscreenShell.Settings.windowDecorationsEnabled = checked
        }

        Bigscreen.SwitchDelegate {
            id: navigationSoundDelegate
            KeyNavigation.down: gameControllerRumbleIntensity

            text: i18n("Navigation sounds")
            description: i18n("Play a sound when the selected item changes in system apps")
            checked: BigscreenShell.Settings.navigationSoundEnabled ? true : false
            onCheckedChanged: BigscreenShell.Settings.navigationSoundEnabled = checked
        }


        Bigscreen.ComboBoxDelegate {
            id: gameControllerRumbleIntensity

            property var strengths: [
                i18n("Off"),
                i18n("Weak"),
                i18n("Medium"),
                i18n("Strong")
            ]

            text: i18n("Navigation rumble")
            model: strengths

            KeyNavigation.down: pmInhibitionDelegate

            function updateIndex() {
                currentIndex = BigscreenShell.Settings.navigationRumbleIntensity;
            }

            Component.onCompleted: updateIndex()
            Connections {
                target: BigscreenShell.Settings
                function onNavigationRumbleIntensityChanged() {
                    gameControllerRumbleIntensity.updateIndex();
                }
            }

            onActivated: {
                BigscreenShell.Settings.navigationRumbleIntensity = currentIndex;
            }

            onDialogOpened: {
                openOnFocusChanged = gameControllerRumbleIntensity;
            }
        }


        Bigscreen.SwitchDelegate {
            id: pmInhibitionDelegate
            KeyNavigation.down: linkRedirectorDelegate

            text: i18n("Power inhibition")
            description: i18n("Prevent the system from automatically sleeping")
            checked: BigscreenShell.Settings.pmInhibitionEnabled ? true : false
            onCheckedChanged: BigscreenShell.Settings.pmInhibitionEnabled = checked
        }

        Bigscreen.SwitchDelegate {
            id: linkRedirectorDelegate
            KeyNavigation.down: defaultBrowserDelegate

            text: i18nc("Clicking links will show a popup that allows sending the link to another device via KDE Connect or a QR code", "Enable Link Redirector")
            description: i18n("Clicking links will show a popup that allows sending the link to another device via KDE Connect or a QR code")
            checked: BigscreenShell.Settings.useLinkRedirector
            onCheckedChanged: BigscreenShell.Settings.useLinkRedirector = checked
        }

        Bigscreen.ComboBoxDelegate {
            id: defaultBrowserDelegate
            KeyNavigation.down: timeDateDelegate
            text: i18n("Default web browser")
            displayText: currentIndex == -1 ? i18nc("When no default web browser is set", "Not set") : currentText

            model: kcm.webBrowserOptionModel
            textRole: "name"
            valueRole: "storageId"
            currentIndex: model.findByStorageId(BigscreenShell.Settings.defaultBrowser)
            onActivated: BigscreenShell.Settings.defaultBrowser = currentValue
            onDialogOpened: openOnFocusChanged = defaultBrowserDelegate
        }

        Bigscreen.ButtonDelegate {
            id: timeDateDelegate
            KeyNavigation.down: reduceMotionDelegate

            icon.name: "preferences-system-time"
            text: i18n("Adjust date and time")

            onClicked: {
                deviceTimeSettings.open();
                openOnFocusChanged = timeDateDelegate;
            }
        }

        QQC2.Label {
            text: i18n("Accessibility")
            font.pixelSize: Bigscreen.Units.headingFontPixelSize

            Layout.topMargin: Kirigami.Units.gridUnit
            Layout.bottomMargin: Kirigami.Units.gridUnit
        }

        Bigscreen.SwitchDelegate {
            id: reduceMotionDelegate
            KeyNavigation.down: homeOverlayShortcut

            text: i18n("Reduce motion")
            description: i18n("Disable focus zoom and reduce interface movement and animations")
            checked: BigscreenShell.Settings.reduceMotion ? true : false
            onCheckedChanged: BigscreenShell.Settings.reduceMotion = checked
        }

        QQC2.Label {
            text: i18n("Shortcuts")
            font.pixelSize: Bigscreen.Units.headingFontPixelSize

            Layout.topMargin: Kirigami.Units.gridUnit
            Layout.bottomMargin: Kirigami.Units.gridUnit
        }

        Bigscreen.ButtonDelegate {
            id: homeOverlayShortcut
            KeyNavigation.down: homescreenShortcutDelegate
            text: i18n("Open home overlay shortcut")
            icon.name: 'preferences-desktop-keyboard-symbolic'

            property string getActionPath: "displayHomeOverlayShortcut"
            property string setActionPath: "setDisplayHomeOverlayShortcut"
            property string resetActionPath: "resetDisplayHomeOverlayShortcut"
            onClicked: {
                shortcutsPicker.title = text;
                shortcutsPicker.currentShortcut = kcm.getShortcut(getActionPath);
                shortcutsPicker.getActionPath = getActionPath;
                shortcutsPicker.setActionPath = setActionPath;
                shortcutsPicker.resetActionPath = resetActionPath;
                openOnFocusChanged = homeOverlayShortcut;
                shortcutsPicker.open();
            }
        }

        Bigscreen.ButtonDelegate {
            id: homescreenShortcutDelegate
            KeyNavigation.down: searchShortcutDelegate
            text: i18n("Open homescreen shortcut")
            icon.name: 'preferences-desktop-keyboard-symbolic'

            property string getActionPath: "displayHomeScreenShortcut"
            property string setActionPath: "setDisplayHomeScreenShortcut"
            property string resetActionPath: "resetDisplayHomeScreenShortcut"
            onClicked: {
                shortcutsPicker.title = text;
                shortcutsPicker.currentShortcut = kcm.getShortcut(getActionPath);
                shortcutsPicker.getActionPath = getActionPath;
                shortcutsPicker.setActionPath = setActionPath;
                shortcutsPicker.resetActionPath = resetActionPath;
                openOnFocusChanged = homescreenShortcutDelegate;
                shortcutsPicker.open();
            }
        }

        Bigscreen.ButtonDelegate {
            id: searchShortcutDelegate
            KeyNavigation.down: settingsShortcutDelegate
            text: i18n("Open search shortcut")
            icon.name: 'preferences-desktop-keyboard-symbolic'

            property string getActionPath: "displaySearchShortcut"
            property string setActionPath: "setDisplaySearchShortcut"
            property string resetActionPath: "resetDisplaySearchShortcut"
            onClicked: {
                shortcutsPicker.title = text;
                shortcutsPicker.currentShortcut = kcm.getShortcut(getActionPath);
                shortcutsPicker.getActionPath = getActionPath;
                shortcutsPicker.setActionPath = setActionPath;
                shortcutsPicker.resetActionPath = resetActionPath;
                openOnFocusChanged = searchShortcutDelegate;
                shortcutsPicker.open();
            }
        }

        Bigscreen.ButtonDelegate {
            id: settingsShortcutDelegate
            KeyNavigation.down: tasksShortcutDelegate
            text: i18n("Open settings shortcut")
            icon.name: 'preferences-desktop-keyboard-symbolic'

            property string getActionPath: "activateSettingsShortcut"
            property string setActionPath: "setActivateSettingsShortcut"
            property string resetActionPath: "resetActivateSettingsShortcut"
            onClicked: {
                shortcutsPicker.title = text;
                shortcutsPicker.currentShortcut = kcm.getShortcut(getActionPath);
                shortcutsPicker.getActionPath = getActionPath;
                shortcutsPicker.setActionPath = setActionPath;
                shortcutsPicker.resetActionPath = resetActionPath;
                openOnFocusChanged = settingsShortcutDelegate;
                shortcutsPicker.open();
            }
        }

        Bigscreen.ButtonDelegate {
            id: tasksShortcutDelegate
            text: i18n("Open tasks shortcut")
            icon.name: 'preferences-desktop-keyboard-symbolic'

            property string getActionPath: "activateTasksShortcut"
            property string setActionPath: "setActivateTasksShortcut"
            property string resetActionPath: "resetActivateTasksShortcut"
            onClicked: {
                shortcutsPicker.title = text;
                shortcutsPicker.currentShortcut = kcm.getShortcut(getActionPath);
                shortcutsPicker.getActionPath = getActionPath;
                shortcutsPicker.setActionPath = setActionPath;
                shortcutsPicker.resetActionPath = resetActionPath;
                openOnFocusChanged = tasksShortcutDelegate;
                shortcutsPicker.open();
            }
        }

        ShortcutsPickerSidebar {
            id: shortcutsPicker
        }

        DeviceTimeSettingsSidebar {
            id: deviceTimeSettings
        }

        ColorSchemeSidebar {
            id: colorSchemeSidebar
        }

        AccentColorSidebar {
            id: accentColorSidebar
            currentColor: kcm.accentColor
        }

        ThemePickerSidebar {
            id: iconThemeSidebar
            title: i18n("Icon theme")
            iconSource: "preferences-desktop-icons"
            themeModel: kcm.iconThemeListModel
            currentTheme: kcm.iconThemeListModel.currentTheme
        }

        ThemePickerSidebar {
            id: plasmaStyleSidebar
            title: i18n("Plasma style")
            iconSource: "preferences-desktop-theme"
            themeModel: kcm.plasmaStyleListModel
            currentTheme: kcm.plasmaStyleListModel.currentTheme
        }

        ThemePickerSidebar {
            id: cursorThemeSidebar
            title: i18n("Cursor theme")
            iconSource: "cursor-arrow"
            themeModel: kcm.cursorThemeListModel
            currentTheme: kcm.cursorThemeListModel.currentTheme
        }
    }
}
