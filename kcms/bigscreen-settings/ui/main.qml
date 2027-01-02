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

    // Focus the setting row that best matches a Settings search query. The
    // sidebar search filters categories by keyword; once one is selected this
    // takes focus into the category page and lands on the matching row.
    function focusSearchResult(query) {
        const raw = String(query || "").trim().toLowerCase();
        if (raw === "") {
            return false;
        }
        const tokens = raw.split(/\s+/).filter(Boolean);
        const searchableSettings = [
            { item: coloredTileDelegate, aliases: "colored tiles tile backgrounds icon tile" },
            { item: wallpaperBlurDelegate, aliases: "wallpaper blur" },
            { item: heroGradientsDelegate, aliases: "hero gradients gradient" },
            { item: keepHomeVisibleDelegate, aliases: "quick settings keep home screen visible overlay" },
            { item: colorSchemeButton, aliases: "color scheme amoled dark theme" },
            { item: customColorsButton, aliases: "custom colors accent color highlight color window background text color focus ring ring only" },
            { item: focusBackgroundDelegate, aliases: "focus background focus wash focus ring ring only accent color" },
            { item: focusZoomDelegate, aliases: "focus zoom icon zoom zoom" },
            { item: searchLauncherButton, aliases: "search launcher launchpad spotlight app launcher" },
            { item: iconThemeButton, aliases: "icon theme icons" },
            { item: plasmaStyleButton, aliases: "plasma style desktop theme widgets panel style" },
            { item: cursorThemeButton, aliases: "cursor theme pointer mouse pointer" },
            { item: hidePowerMenuUserInfoDelegate, aliases: "power menu hide user info avatar account center icons" },
            { item: clockSizeDelegate, aliases: "clock size" },
            { item: clockWeightDelegate, aliases: "clock thickness clock weight" },
            { item: clockSpacingDelegate, aliases: "clock letter spacing" },
            { item: clockShowClockDelegate, aliases: "show clock time" },
            { item: clockSecondsDelegate, aliases: "show seconds" },
            { item: clockDateDelegate, aliases: "show date" },
            { item: settingsCategoriesDelegate, aliases: "settings app show categories group categories" },
            { item: settingsDefaultOrderDelegate, aliases: "settings app default entry order alphabetical order" },
            { item: windowDecorationsDelegate, aliases: "window decorations frame" },
            { item: navigationSoundDelegate, aliases: "navigation sounds sound" },
            { item: gameControllerRumbleIntensity, aliases: "navigation rumble gamepad controller vibration" },
            { item: pmInhibitionDelegate, aliases: "power inhibition sleep prevent sleep" },
            { item: linkRedirectorDelegate, aliases: "link redirector links popup qr code" },
            { item: defaultBrowserDelegate, aliases: "default web browser browser" },
            { item: timeDateDelegate, aliases: "adjust date and time timezone time zone date time clock" },
            { item: screenLockDelegate, aliases: "screen locking lock auto lock password" },
            { item: screenLockTimeoutDelegate, aliases: "screen lock timeout minutes idle" },
            { item: lockOnResumeDelegate, aliases: "lock on resume wake" },
            { item: requirePasswordDelegate, aliases: "require password unlock lock" },
            { item: screenOffDelegate, aliases: "turn off screen idle display power sleep" },
            { item: screenOffTimeoutDelegate, aliases: "turn off screen timeout minutes idle power sleep" },
            { item: reduceMotionDelegate, aliases: "reduce motion accessibility animations" },
            { item: homeOverlayShortcut, aliases: "shortcuts open home overlay shortcut" },
            { item: homescreenShortcutDelegate, aliases: "shortcuts open homescreen shortcut" },
            { item: searchShortcutDelegate, aliases: "shortcuts open search shortcut" },
            { item: settingsShortcutDelegate, aliases: "shortcuts open settings shortcut" },
            { item: tasksShortcutDelegate, aliases: "shortcuts open tasks shortcut" }
        ];

        let best = null;
        let bestScore = -1;
        for (const setting of searchableSettings) {
            const item = setting.item;
            if (!item || !item.visible) {
                continue;
            }
            const title = String(item.text || "").toLowerCase();
            const description = String(item.description || "").toLowerCase();
            const haystack = title + " " + description + " " + setting.aliases;
            if (!tokens.every(token => haystack.includes(token))) {
                continue;
            }
            let score = 0;
            if (title === raw) {
                score += 1000;
            } else if (title.includes(raw)) {
                score += 500;
            }
            if (tokens.every(token => title.includes(token))) {
                score += 200;
            }
            score += tokens.filter(token => title.includes(token)).length * 100;
            if (score > bestScore) {
                best = item;
                bestScore = score;
            }
        }
        if (!best) {
            return false;
        }
        openOnFocusChanged = best;
        best.forceActiveFocus();
        return true;
    }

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

            KeyNavigation.down: keepHomeVisibleDelegate

            onCheckedChanged: kcm.setUseHeroGradients(checked);
        }

        Bigscreen.SwitchDelegate {
            id: keepHomeVisibleDelegate
            raisedBackground: true

            text: i18n("Keep home screen in quick settings")
            description: i18n("Keep the home screen visible behind quick settings instead of switching to the wallpaper")

            KeyNavigation.down: colorSchemeButton

            checked: BigscreenShell.Settings.keepHomeScreenVisibleInQuickSettings
            onCheckedChanged: BigscreenShell.Settings.keepHomeScreenVisibleInQuickSettings = checked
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

            KeyNavigation.down: customColorsButton

            text: i18n("Color scheme")
            description: i18n("Set the system colors")

            onClicked: {
                colorSchemeSidebar.open();
                openOnFocusChanged = colorSchemeButton;
            }
        }

        Bigscreen.ButtonDelegate {
            id: customColorsButton
            raisedBackground: true
            KeyNavigation.down: focusBackgroundDelegate

            text: i18n("Custom colors")
            description: i18n("Change individual interface colors, including the accent color, or reset them to the color scheme")

            onClicked: {
                customColorsSidebar.open();
                openOnFocusChanged = customColorsButton;
            }
        }

        Bigscreen.SwitchDelegate {
            id: focusBackgroundDelegate
            raisedBackground: true
            KeyNavigation.down: focusZoomDelegate

            text: i18n("Focus background wash")
            description: i18n("Fill focused items with the accent color; turn off to show only the focus ring")
            checked: BigscreenShell.Settings.focusBackgroundEnabled
            onCheckedChanged: BigscreenShell.Settings.focusBackgroundEnabled = checked
        }

        Bigscreen.SwitchDelegate {
            id: focusZoomDelegate
            raisedBackground: true
            KeyNavigation.down: searchLauncherButton

            text: i18n("Focus zoom")
            description: BigscreenShell.Settings.reduceMotion
                ? i18n("Focus zoom is off while Reduce motion is enabled")
                : i18n("Zoom focused items when navigating with buttons or hovering with the mouse")
            enabled: !BigscreenShell.Settings.reduceMotion
            checked: BigscreenShell.Settings.focusZoomEnabled && !BigscreenShell.Settings.reduceMotion
            onCheckedChanged: {
                if (!BigscreenShell.Settings.reduceMotion) {
                    BigscreenShell.Settings.focusZoomEnabled = checked;
                }
            }
        }

        Bigscreen.ButtonDelegate {
            id: searchLauncherButton
            raisedBackground: true
            KeyNavigation.down: iconThemeButton

            text: i18n("Search launcher")
            description: {
                const launcherName = kcm.launchpadOptionModel.nameForStorageId(kcm.searchLauncherApp);
                return launcherName.length > 0
                    ? i18n("Open %1", launcherName)
                    : i18n("Open Bigscreen's built-in search");
            }

            onClicked: {
                searchLauncherSidebar.open();
                openOnFocusChanged = searchLauncherButton;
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
            KeyNavigation.down: hidePowerMenuUserInfoDelegate

            text: i18n("Cursor theme")
            description: i18n("Choose the mouse pointer style")

            onClicked: {
                cursorThemeSidebar.open();
                openOnFocusChanged = cursorThemeButton;
            }
        }

        Bigscreen.SwitchDelegate {
            id: hidePowerMenuUserInfoDelegate
            raisedBackground: true
            KeyNavigation.down: clockSizeDelegate

            text: i18n("Hide user info in power menu")
            description: i18n("Hide the account name and avatar, and center the power actions")
            checked: BigscreenShell.Settings.hidePowerMenuUserInfo
            onCheckedChanged: BigscreenShell.Settings.hidePowerMenuUserInfo = checked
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
            KeyNavigation.down: screenLockDelegate

            icon.name: "preferences-system-time"
            text: i18n("Adjust date and time")

            onClicked: {
                deviceTimeSettings.open();
                openOnFocusChanged = timeDateDelegate;
            }
        }

        QQC2.Label {
            text: i18n("Screen & Power")
            font.pixelSize: Bigscreen.Units.headingFontPixelSize

            Layout.topMargin: Kirigami.Units.gridUnit
            Layout.bottomMargin: Kirigami.Units.gridUnit
        }

        Bigscreen.SwitchDelegate {
            id: screenLockDelegate
            KeyNavigation.down: screenLockTimeoutDelegate

            text: i18n("Screen locking")
            description: i18n("Automatically lock the screen after the timeout")
            checked: kcm.screenLockEnabled()
            onCheckedChanged: kcm.setScreenLockEnabled(checked)
        }

        Bigscreen.ButtonDelegate {
            id: screenLockTimeoutDelegate
            KeyNavigation.down: lockOnResumeDelegate

            property int timeoutMinutes: kcm.screenLockTimeoutMinutes()
            text: i18n("Lock after idle")
            description: timeoutMinutes > 0
                ? i18np("%1 minute", "%1 minutes", timeoutMinutes)
                : i18n("Never")
            icon.name: "system-lock-screen"

            onClicked: {
                screenLockTimeoutSlider.value = timeoutMinutes;
                screenLockTimeoutDialog.open();
                openOnFocusChanged = screenLockTimeoutDelegate;
            }

            Bigscreen.Dialog {
                id: screenLockTimeoutDialog
                title: i18n("Lock after idle")
                standardButtons: Bigscreen.Dialog.Ok | Bigscreen.Dialog.Cancel
                openFocusItem: contentItem

                contentItem: Bigscreen.ButtonDelegate {
                    contentItem: RowLayout {
                        spacing: Kirigami.Units.smallSpacing

                        QQC2.Slider {
                            id: screenLockTimeoutSlider
                            Layout.fillWidth: true
                            from: 0
                            to: 60
                            stepSize: 1
                            snapMode: QQC2.Slider.SnapAlways
                        }

                        QQC2.Label {
                            text: screenLockTimeoutSlider.value > 0
                                ? i18np("%1 min", "%1 min", Math.round(screenLockTimeoutSlider.value))
                                : i18n("Off")
                            font.pixelSize: Bigscreen.Units.defaultFontPixelSize
                        }
                    }
                    KeyNavigation.down: screenLockTimeoutDialog.footer
                    Keys.onLeftPressed: event => {
                        screenLockTimeoutSlider.value = Math.max(screenLockTimeoutSlider.from, screenLockTimeoutSlider.value - 1);
                        event.accepted = true;
                    }
                    Keys.onRightPressed: event => {
                        screenLockTimeoutSlider.value = Math.min(screenLockTimeoutSlider.to, screenLockTimeoutSlider.value + 1);
                        event.accepted = true;
                    }
                }

                onAccepted: {
                    const minutes = Math.round(screenLockTimeoutSlider.value);
                    kcm.setScreenLockTimeoutMinutes(minutes);
                    screenLockTimeoutDelegate.timeoutMinutes = minutes;
                }
            }
        }

        Bigscreen.SwitchDelegate {
            id: lockOnResumeDelegate
            KeyNavigation.down: requirePasswordDelegate

            text: i18n("Lock on resume")
            description: i18n("Require unlocking when waking from sleep")
            checked: kcm.lockOnResume()
            onCheckedChanged: kcm.setLockOnResume(checked)
        }

        Bigscreen.SwitchDelegate {
            id: requirePasswordDelegate
            KeyNavigation.down: screenOffDelegate

            text: i18n("Require password")
            description: i18n("Ask for a password when unlocking the screen")
            checked: kcm.requirePasswordOnUnlock()
            onCheckedChanged: kcm.setRequirePasswordOnUnlock(checked)
        }

        Bigscreen.SwitchDelegate {
            id: screenOffDelegate
            KeyNavigation.down: screenOffTimeoutDelegate

            text: i18n("Turn off screen when idle")
            description: i18n("Power off the display after inactivity")
            checked: kcm.turnOffScreenWhenIdle()
            onCheckedChanged: kcm.setTurnOffScreenWhenIdle(checked)
        }

        Bigscreen.ButtonDelegate {
            id: screenOffTimeoutDelegate
            KeyNavigation.down: reduceMotionDelegate

            property int timeoutMinutes: kcm.turnOffScreenTimeoutMinutes()
            text: i18n("Turn off screen after")
            description: timeoutMinutes > 0
                ? i18np("%1 minute", "%1 minutes", timeoutMinutes)
                : i18n("Never")
            icon.name: "preferences-system-power-management"

            onClicked: {
                screenOffTimeoutSlider.value = timeoutMinutes;
                screenOffTimeoutDialog.open();
                openOnFocusChanged = screenOffTimeoutDelegate;
            }

            Bigscreen.Dialog {
                id: screenOffTimeoutDialog
                title: i18n("Turn off screen after")
                standardButtons: Bigscreen.Dialog.Ok | Bigscreen.Dialog.Cancel
                openFocusItem: contentItem

                contentItem: Bigscreen.ButtonDelegate {
                    contentItem: RowLayout {
                        spacing: Kirigami.Units.smallSpacing

                        QQC2.Slider {
                            id: screenOffTimeoutSlider
                            Layout.fillWidth: true
                            from: 0
                            to: 60
                            stepSize: 1
                            snapMode: QQC2.Slider.SnapAlways
                        }

                        QQC2.Label {
                            text: screenOffTimeoutSlider.value > 0
                                ? i18np("%1 min", "%1 min", Math.round(screenOffTimeoutSlider.value))
                                : i18n("Off")
                            font.pixelSize: Bigscreen.Units.defaultFontPixelSize
                        }
                    }
                    KeyNavigation.down: screenOffTimeoutDialog.footer
                    Keys.onLeftPressed: event => {
                        screenOffTimeoutSlider.value = Math.max(screenOffTimeoutSlider.from, screenOffTimeoutSlider.value - 1);
                        event.accepted = true;
                    }
                    Keys.onRightPressed: event => {
                        screenOffTimeoutSlider.value = Math.min(screenOffTimeoutSlider.to, screenOffTimeoutSlider.value + 1);
                        event.accepted = true;
                    }
                }

                onAccepted: {
                    const minutes = Math.round(screenOffTimeoutSlider.value);
                    kcm.setTurnOffScreenTimeoutMinutes(minutes);
                    screenOffTimeoutDelegate.timeoutMinutes = minutes;
                    screenOffDelegate.checked = Qt.binding(() => kcm.turnOffScreenWhenIdle());
                }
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

        SearchLauncherSidebar {
            id: searchLauncherSidebar
        }

        ColorSchemeSidebar {
            id: colorSchemeSidebar
        }

        CustomColorsSidebar {
            id: customColorsSidebar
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
