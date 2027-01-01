/*
    SPDX-FileCopyrightText: 2019 Aditya Mehra <aix.m@outlook.com>
    SPDX-FileCopyrightText: 2025 Seshan Ravikumar <seshan@sineware.ca>
    SPDX-License-Identifier: GPL-2.0-or-later
*/

import QtQuick
import QtQuick.Layouts
import QtQuick.Window
import QtQuick.Controls as Controls

import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen
import org.kde.bigscreen.ui as BigscreenUI
import org.kde.bigscreen.shell as BigscreenShell
import org.kde.plasma.workspace.keyboardlayout as Keyboards
import org.kde.private.biglauncher
import org.kde.layershell as LayerShell
import org.kde.plasma.plasmoid

import "homeoverlay"

Window {
    id: root
    title: i18n("Edit Home Screen")

    LayerShell.Window.scope: "utility"
    LayerShell.Window.anchors: LayerShell.Window.AnchorTop | LayerShell.Window.AnchorLeft | LayerShell.Window.AnchorRight | LayerShell.Window.AnchorBottom
    LayerShell.Window.layer: LayerShell.Window.LayerTop
    LayerShell.Window.exclusionZone: -1

    flags: Qt.FramelessWindowHint
    color: 'transparent'

    property int currentPageIndex: 0
    property bool widgetBrowserVisible: false
    property var widgetApplets: []
    property var widgetScales: ({})
    property int pendingWidgetFocusIndex: 0

    signal widgetPlacementRequested(string pluginName)
    signal widgetMoveRequested(int appletId)

    function refreshWidgetList() {
        widgetApplets = Plasmoid.applets.slice();
        widgetScales = readWidgetScales();
    }

    function readWidgetScales() {
        try {
            const scales = JSON.parse(Plasmoid.configuration.widgetScales || "{}");
            return scales && typeof scales === "object" && !Array.isArray(scales) ? scales : {};
        } catch (error) {
            return {};
        }
    }

    function widgetScaleFor(appletId) {
        const value = Number(widgetScales[String(appletId)]);
        if (!isFinite(value) || value <= 0) {
            return 1.0;
        }
        return Math.max(0.5, Math.min(2.5, value));
    }

    function setWidgetScale(appletId, scale) {
        const clamped = Math.max(0.5, Math.min(2.5, scale));
        const scales = readWidgetScales();
        scales[String(appletId)] = clamped;
        Plasmoid.configuration.widgetScales = JSON.stringify(scales);
        widgetScales = scales;
    }

    function widgetControlAt(index, controlName) {
        const row = widgetManagementList.itemAtIndex(index);
        return row ? row[controlName] : null;
    }

    function focusWidgetControl(index, controlName) {
        if (index < 0 || index >= widgetApplets.length) {
            browseWidgetsButton.forceActiveFocus();
            return;
        }

        widgetManagementList.positionViewAtIndex(index, ListView.Contain);
        Qt.callLater(() => {
            const control = root.widgetControlAt(index, controlName);
            if (control) {
                control.forceActiveFocus();
            }
        });
    }

    function removeWidget(applet, index) {
        const removeAction = applet.internalAction("remove");
        if (!removeAction || !removeAction.enabled) {
            Plasmoid.showOSD(i18n("This widget cannot be removed while the home screen is locked."), "dialog-warning");
            return;
        }

        pendingWidgetFocusIndex = Math.max(0, Math.min(index, widgetApplets.length - 2));
        removeAction.trigger();
        widgetRemovalFocusTimer.start();
        Bigscreen.NavigationRumble.playConfirmRumble();
    }

    function moveWidget(applet, index) {
        pendingWidgetFocusIndex = index;
        root.widgetMoveRequested(applet.id);
        root.hideOverlay();
        Bigscreen.NavigationRumble.playConfirmRumble();
    }

    function showOverlay() {
        refreshWidgetList();
        widgetBrowserVisible = false;
        favsContainerAddSection.positionViewAtBeginning();
        favsContainerRemoveSection.positionViewAtBeginning();
        root.showFullScreen();
    }

    function hideOverlay() {
        widgetBrowserVisible = false;
        root.close();
    }

    onActiveChanged: {
        if (!active) {
            hideOverlay();
        }
    }

    Connections {
        target: Plasmoid.containment
        ignoreUnknownSignals: true
        function onAppletsChanged() {
            root.refreshWidgetList();
            if (widgetRemovalFocusTimer.running) {
                widgetRemovalFocusTimer.restart();
            }
        }
    }

    Connections {
        target: Plasmoid.configuration
        function onWidgetScalesChanged() {
            root.widgetScales = root.readWidgetScales();
        }
    }

    Timer {
        id: widgetRemovalFocusTimer
        interval: 150
        onTriggered: {
            root.refreshWidgetList();
            if (root.widgetApplets.length > 0) {
                root.focusWidgetControl(Math.min(root.pendingWidgetFocusIndex, root.widgetApplets.length - 1), "moveButton");
            } else {
                browseWidgetsButton.forceActiveFocus();
            }
        }
    }

    onVisibleChanged: {
        if (visible) {
            opacityAnim.to = 1;
            opacityAnim.restart();

            pagePickerList.currentIndex = root.currentPageIndex;
            pagePickerList.forceActiveFocus();
        }
    }

    onClosing: (close) => {
        if (windowContents.opacity !== 0) {
            close.accepted = false;
            opacityAnim.to = 0;
            opacityAnim.restart();
        }
    }

    Rectangle {
        id: windowContents
        anchors.fill: parent

        color: Qt.rgba(Kirigami.Theme.backgroundColor.r, Kirigami.Theme.backgroundColor.g, Kirigami.Theme.backgroundColor.b, 0.8)

        opacity: 0
        NumberAnimation on opacity {
            id: opacityAnim
            duration: 400
            easing.type: Easing.OutCubic
            onFinished: {
                if (windowContents.opacity === 0) {
                    root.close();
                }
            }
        }

        BigscreenUI.BackHandler.onActivated: {
            Bigscreen.NavigationRumble.playNavigationRumble();
            root.hideOverlay()
        }

        Kirigami.Theme.inherit: false
        Kirigami.Theme.colorSet: Kirigami.Theme.View

        Rectangle {
            id: backgroundPanel
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            height: column.height - titleHeading.height - Kirigami.Units.gridUnit * 2
            color: Kirigami.Theme.backgroundColor
        }

        ColumnLayout {
            id: column
            anchors.fill: parent

            Kirigami.Heading {
                id: titleHeading
                Layout.fillWidth: true
                Layout.margins: Kirigami.Units.gridUnit
                text: root.title

                font.weight: Font.Light

                color: Kirigami.Theme.textColor
                fontSizeMode: Text.Fit
                minimumPixelSize: 16
                font.pixelSize: 32
            }

            RowLayout {
                Layout.fillHeight: true
                Layout.fillWidth: true
                spacing: 0

                // Left sidebar: page picker (settings-app style)
                Rectangle {
                    id: sidebar
                    Layout.fillHeight: true
                    Layout.preferredWidth: Math.max(Kirigami.Units.gridUnit * 20, root.width * 0.20)

                    color: Qt.rgba(Kirigami.Theme.backgroundColor.r, Kirigami.Theme.backgroundColor.g, Kirigami.Theme.backgroundColor.b, 0.8)

                    ListView {
                        id: pagePickerList
                        anchors.fill: parent
                        leftMargin: Kirigami.Units.gridUnit + Kirigami.Units.largeSpacing
                        rightMargin: Kirigami.Units.gridUnit + Kirigami.Units.largeSpacing
                        topMargin: Kirigami.Units.largeSpacing
                        bottomMargin: Kirigami.Units.largeSpacing
                        spacing: Kirigami.Units.largeSpacing
                        keyNavigationEnabled: true

                        KeyNavigation.right: [favsContainerAddSection, showWeatherToggle, hiddenAppsList, browseWidgetsButton][root.currentPageIndex]

                        model: [i18n("Favorites"), i18n("Launcher Sections"), i18n("Hidden Apps"), i18n("Widgets")]

                        onCurrentItemChanged: {
                            if (currentItem) {
                                currentItem.forceActiveFocus();
                            }
                            Bigscreen.NavigationRumble.playNavigationRumble();
                        }

                        delegate: Controls.Button {
                            id: pageDelegate
                            required property int index
                            required property string modelData

                            width: pagePickerList.width - pagePickerList.leftMargin - pagePickerList.rightMargin
                            text: modelData

                            leftPadding: Kirigami.Units.gridUnit * 2
                            rightPadding: Kirigami.Units.gridUnit * 2
                            topPadding: Kirigami.Units.largeSpacing
                            bottomPadding: Kirigami.Units.largeSpacing

                            readonly property bool selected: root.currentPageIndex === index

                            scale: (ListView.isCurrentItem && pagePickerList.activeFocus && !BigscreenShell.Settings.reduceMotion) ? 1.05 : 1.0
                            z: scale > 1 ? 1 : 0
                            Behavior on scale {
                                NumberAnimation {
                                    duration: Kirigami.Units.shortDuration
                                    easing.type: Easing.OutCubic
                                }
                            }

                            onClicked: {
                                root.currentPageIndex = index;
                                Bigscreen.NavigationRumble.playConfirmRumble();
                            }

                            BigscreenUI.EnterKeyHandler.enabled: true

                            background: Bigscreen.DelegateBackground {
                                control: pageDelegate
                                raisedBackground: false
                                translucentHighlight: true
                                highlighted: pageDelegate.selected
                                borderHighlighted: highlighted || (pageDelegate.ListView.isCurrentItem && pagePickerList.activeFocus)
                            }

                            contentItem: Kirigami.Heading {
                                text: pageDelegate.text
                                font.weight: Font.Medium
                                elide: Text.ElideRight
                            }
                        }
                    }
                }

                StackLayout {
                    id: editStack
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    currentIndex: root.currentPageIndex

                    ColumnLayout {
                        Layout.fillHeight: true
                        Layout.fillWidth: true

                        Controls.Label {
                            text: i18n("Change Favorites Order")
                            font.pixelSize: Bigscreen.Units.headingFontPixelSize
                            elide: Text.ElideRight
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.rightMargin: Kirigami.Units.gridUnit
                            Layout.topMargin: Kirigami.Units.gridUnit
                            Layout.bottomMargin: Kirigami.Units.largeSpacing
                            Layout.fillWidth: true
                        }
                        Controls.Label {
                            text: i18n("To change the order of the favorites, hold the select button on a favorite on the home screen and choose Move.")
                            wrapMode: Text.WordWrap
                            Layout.fillWidth: true
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.rightMargin: Kirigami.Units.gridUnit
                            font.pixelSize: Bigscreen.Units.defaultFontPixelSize
                            color: Kirigami.Theme.disabledTextColor
                        }

                        RowLayout {
                            Layout.fillHeight: true
                            Layout.fillWidth: true

                            ListView {
                                id: favsContainerAddSection

                                Layout.margins: Kirigami.Units.gridUnit
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                                KeyNavigation.right: favsContainerRemoveSection
                                KeyNavigation.left: pagePickerList

                                model: Plasmoid.applicationListModel
                                clip: true
                                keyNavigationEnabled: true
                                snapMode: ListView.SnapOneItem
                                spacing: Kirigami.Units.smallSpacing

                                Kirigami.Theme.inherit: false
                                Kirigami.Theme.colorSet: Kirigami.Theme.Window

                                header: Controls.Label {
                                    text: i18n("Add Favorites")
                                    font.pixelSize: Bigscreen.Units.headingFontPixelSize
                                    elide: Text.ElideRight
                                    bottomPadding: Kirigami.Units.largeSpacing
                                }

                                delegate: Bigscreen.ButtonDelegate {
                                    width: favsContainerAddSection.width
                                    text: model.ApplicationNameRole
                                    icon.name: model.ApplicationIconRole
                                    trailing: Kirigami.Icon {
                                        source: "list-add-symbolic"
                                        implicitWidth: Kirigami.Units.iconSizes.smallMedium
                                        implicitHeight: Kirigami.Units.iconSizes.smallMedium
                                    }
                                    onClicked: {
                                        FavsManager.addFav(Plasmoid.applicationListModel.itemMap(index));
                                        Bigscreen.NavigationRumble.playConfirmRumble();
                                    }
                                }
                            }

                            ListView {
                                id: favsContainerRemoveSection

                                Layout.margins: Kirigami.Units.gridUnit
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                                KeyNavigation.left: favsContainerAddSection
                                KeyNavigation.right: favsReorderSection

                                model: Plasmoid.favsListModel
                                clip: true
                                keyNavigationEnabled: true
                                snapMode: ListView.SnapOneItem
                                spacing: Kirigami.Units.smallSpacing

                                Kirigami.Theme.inherit: false
                                Kirigami.Theme.colorSet: Kirigami.Theme.Window

                                header: Controls.Label {
                                    text: i18n("Remove Favorites")
                                    font.pixelSize: Bigscreen.Units.headingFontPixelSize
                                    elide: Text.ElideRight
                                    bottomPadding: Kirigami.Units.largeSpacing
                                }

                                delegate: Bigscreen.ButtonDelegate {
                                    width: favsContainerRemoveSection.width
                                    text: model.ApplicationNameRole
                                    icon.name: model.ApplicationIconRole
                                    trailing: Kirigami.Icon {
                                        source: "list-remove-symbolic"
                                        implicitWidth: Kirigami.Units.iconSizes.smallMedium
                                        implicitHeight: Kirigami.Units.iconSizes.smallMedium
                                    }
                                    onClicked: {
                                        FavsManager.removeFav(Plasmoid.favsListModel.itemMap(index));
                                        Bigscreen.NavigationRumble.playConfirmRumble()
                                    }
                                }
                            }

                            // Reorder column: OK picks up the highlighted app
                            // (focus ring), Up/Down walk it through the list,
                            // OK again drops it, Back puts it back.
                            ListView {
                                id: favsReorderSection

                                Layout.margins: Kirigami.Units.gridUnit
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                                KeyNavigation.left: favsContainerRemoveSection

                                model: Plasmoid.favsListModel
                                clip: true
                                keyNavigationEnabled: true
                                snapMode: ListView.SnapOneItem
                                spacing: Kirigami.Units.smallSpacing

                                // Pick-up state
                                property bool moving: false
                                property int originalIndex: -1

                                function moveCurrent(delta) {
                                    const target = currentIndex + delta;
                                    if (target < 0 || target >= count) {
                                        return;
                                    }
                                    FavsManager.moveFav(Plasmoid.favsListModel.itemMap(currentIndex), target);
                                    currentIndex = target;
                                    Bigscreen.NavigationRumble.playNavigationRumble();
                                }

                                function pickUp() {
                                    if (moving) {
                                        moving = false;
                                        originalIndex = -1;
                                        Bigscreen.NavigationRumble.playConfirmRumble();
                                    } else {
                                        moving = true;
                                        originalIndex = currentIndex;
                                        forceActiveFocus();
                                        Bigscreen.NavigationSoundEffects.playMovingSound();
                                    }
                                }

                                function cancelMoving() {
                                    if (!moving) {
                                        return;
                                    }
                                    moving = false;
                                    if (originalIndex >= 0 && currentIndex !== originalIndex) {
                                        FavsManager.moveFav(Plasmoid.favsListModel.itemMap(currentIndex), originalIndex);
                                        currentIndex = originalIndex;
                                    }
                                    originalIndex = -1;
                                }

                                Kirigami.Theme.inherit: false
                                Kirigami.Theme.colorSet: Kirigami.Theme.Window

                                header: ColumnLayout {
                                    spacing: Kirigami.Units.smallSpacing

                                    Item {
                                        Layout.fillWidth: true
                                        Layout.preferredHeight: Kirigami.Units.largeSpacing
                                    }

                                    Controls.Label {
                                        text: i18n("Reorder Favorites")
                                        font.pixelSize: Bigscreen.Units.headingFontPixelSize
                                        elide: Text.ElideRight
                                    }
                                    Controls.Label {
                                        text: favsReorderSection.moving
                                            ? i18n("Move with \u25B2 \u25BC — OK to place, Back to cancel")
                                            : i18n("OK picks up an app, then \u25B2 \u25BC to move it")
                                        color: favsReorderSection.moving
                                            ? Kirigami.Theme.highlightColor
                                            : Kirigami.Theme.disabledTextColor
                                        elide: Text.ElideRight
                                        wrapMode: Text.WordWrap
                                    }
                                }

                                delegate: Bigscreen.ButtonDelegate {
                                    id: reorderTile
                                    width: favsReorderSection.width
                                    text: model.ApplicationNameRole
                                    icon.name: model.ApplicationIconRole

                                    onClicked: favsReorderSection.pickUp()

                                    // Obvious ring around the app being moved
                                    background: Rectangle {
                                        radius: Kirigami.Units.smallSpacing
                                        color: reorderTile.activeFocus || reorderTile.highlighted
                                            ? Kirigami.Theme.highlightColor
                                            : "transparent"
                                        opacity: reorderTile.activeFocus || reorderTile.highlighted ? 0.25 : 0

                                        Rectangle {
                                            anchors.fill: parent
                                            radius: parent.radius
                                            color: "transparent"
                                            border.color: Kirigami.Theme.highlightColor
                                            border.width: favsReorderSection.moving && reorderTile.ListView.isCurrentItem
                                                ? Kirigami.Units.smallSpacing
                                                : 0
                                        }
                                    }
                                }

                                Keys.onLeftPressed: (event) => { event.accepted = moving; }
                                Keys.onRightPressed: (event) => { event.accepted = moving; }
                                Keys.onReturnPressed: (event) => { pickUp(); event.accepted = true; }
                                Keys.onEnterPressed: (event) => { pickUp(); event.accepted = true; }
                                // While not moving, built-in key navigation
                                // walks focus between entries; while moving,
                                // the same arrows reorder instead.
                                Keys.onUpPressed: (event) => {
                                    if (moving) {
                                        moveCurrent(-1);
                                        event.accepted = true;
                                    } else {
                                        event.accepted = false;
                                    }
                                }
                                Keys.onDownPressed: (event) => {
                                    if (moving) {
                                        moveCurrent(1);
                                        event.accepted = true;
                                    } else {
                                        event.accepted = false;
                                    }
                                }
                                Keys.onBackPressed: (event) => {
                                    if (moving) {
                                        cancelMoving();
                                        event.accepted = true;
                                    } else {
                                        event.accepted = false;
                                    }
                                }
                                Keys.onEscapePressed: (event) => {
                                    if (moving) {
                                        cancelMoving();
                                        event.accepted = true;
                                    } else {
                                        event.accepted = false;
                                    }
                                }
                            }
                        }
                    }

                    ColumnLayout {
                        id: launcherSectionsPage
                        Layout.fillHeight: true
                        Layout.fillWidth: true
                        spacing: Kirigami.Units.smallSpacing

                        Controls.Label {
                            text: i18n("Launcher Sections")
                            font.pixelSize: Bigscreen.Units.headingFontPixelSize
                            elide: Text.ElideRight
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.topMargin: Kirigami.Units.gridUnit
                            Layout.bottomMargin: Kirigami.Units.largeSpacing
                        }

                        Bigscreen.SwitchDelegate {
                            id: showWeatherToggle
                            Layout.fillWidth: true
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.rightMargin: Kirigami.Units.gridUnit

                            text: i18n("Show Weather")
                            description: i18n("Current temperature and conditions under the clock (Open-Meteo, free, no API key)")
                            checked: Plasmoid.configuration.showWeather

                            KeyNavigation.left: pagePickerList
                            KeyNavigation.down: weatherLocationInput

                            onToggled: BigLauncherDbusAdapterInterface.setShowWeather(checked)
                        }

                        Kirigami.InlineMessage {
                            id: weatherLocationHint
                            Layout.fillWidth: true
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.rightMargin: Kirigami.Units.gridUnit
                            visible: showWeatherToggle.checked && Plasmoid.configuration.weatherLocation.trim() === ""
                            type: Kirigami.MessageType.Information
                            text: i18n("Set a location below to show the weather")
                        }

                        RowLayout {
                            id: weatherLocationField
                            Layout.fillWidth: true
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.rightMargin: Kirigami.Units.gridUnit
                            spacing: Kirigami.Units.largeSpacing

                            ColumnLayout {
                                Layout.fillWidth: true
                                spacing: Kirigami.Units.smallSpacing

                                Controls.Label {
                                    text: i18n("Location")
                                    color: "white"
                                }
                                Controls.Label {
                                    Layout.fillWidth: true
                                    text: i18n("City for the weather, e.g. \"Portland\" or \"Berlin, DE\"")
                                    color: Qt.rgba(1, 1, 1, 0.6)
                                    font.pixelSize: 14
                                    wrapMode: Text.Wrap
                                }
                            }

                            Controls.TextField {
                                id: weatherLocationInput
                                Layout.preferredWidth: Kirigami.Units.gridUnit * 9
                                text: Plasmoid.configuration.weatherLocation
                                placeholderText: i18n("City name")
                                onEditingFinished: {
                                    if (text !== Plasmoid.configuration.weatherLocation) {
                                        BigLauncherDbusAdapterInterface.setWeatherLocation(text);
                                    }
                                }
                                // Bring the on-screen keyboard up while this
                                // field is focused, drop it after leaving.
                                onActiveFocusChanged: {
                                    if (!Keyboards.KWinVirtualKeyboard.available) {
                                        return;
                                    }
                                    Keyboards.KWinVirtualKeyboard.mode = activeFocus
                                        ? Keyboards.KWinVirtualKeyboard.AnyInput
                                        : Keyboards.KWinVirtualKeyboard.Never;
                                }
                                // Key navigation lives on the (focusable) text
                                // field itself — the surrounding row is a plain
                                // layout and cannot take focus.
                                KeyNavigation.left: pagePickerList
                                KeyNavigation.up: showWeatherToggle
                                KeyNavigation.down: showWeatherLocationToggle
                            }
                        }

                        Bigscreen.SwitchDelegate {
                            id: showWeatherLocationToggle
                            Layout.fillWidth: true
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.rightMargin: Kirigami.Units.gridUnit

                            text: i18n("Show Location in Weather")
                            description: checked ? i18n("Location name shown left of the temperature")
                                                 : i18n("Only the temperature and condition are shown")
                            checked: Plasmoid.configuration.showWeatherLocation

                            KeyNavigation.left: pagePickerList
                            KeyNavigation.up: weatherLocationInput
                            KeyNavigation.down: weatherUnitsToggle

                            onToggled: BigLauncherDbusAdapterInterface.setShowWeatherLocation(checked)
                        }

                        Bigscreen.SwitchDelegate {
                            id: weatherUnitsToggle
                            Layout.fillWidth: true
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.rightMargin: Kirigami.Units.gridUnit

                            text: i18n("Fahrenheit")
                            description: checked ? i18n("Showing Fahrenheit") : i18n("Showing Celsius")
                            checked: Plasmoid.configuration.weatherUnits === "fahrenheit"

                            KeyNavigation.left: pagePickerList
                            KeyNavigation.up: showWeatherLocationToggle
                            KeyNavigation.down: showHeroToggle

                            onToggled: BigLauncherDbusAdapterInterface.setWeatherUnits(checked ? "fahrenheit" : "celsius")
                        }

                        Bigscreen.SwitchDelegate {
                            id: showHeroToggle
                            Layout.fillWidth: true
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.rightMargin: Kirigami.Units.gridUnit

                            text: i18n("Show Hero")
                            description: i18n("Immersive artwork band behind the rows; app art via SteamGridDB")
                            checked: Plasmoid.configuration.showHero

                            KeyNavigation.left: pagePickerList
                            KeyNavigation.up: weatherUnitsToggle
                            KeyNavigation.down: sgdbKeyInput

                            onToggled: BigLauncherDbusAdapterInterface.setShowHero(checked)
                        }

                        RowLayout {
                            id: sgdbKeyField
                            Layout.fillWidth: true
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.rightMargin: Kirigami.Units.gridUnit
                            spacing: Kirigami.Units.largeSpacing

                            ColumnLayout {
                                Layout.fillWidth: true
                                spacing: Kirigami.Units.smallSpacing

                                Controls.Label {
                                    text: i18n("SteamGridDB API Key")
                                    color: "white"
                                }
                                Controls.Label {
                                    Layout.fillWidth: true
                                    text: i18n("Free key from steamgriddb.com — powers hero art for applications")
                                    color: Qt.rgba(1, 1, 1, 0.6)
                                    font.pixelSize: 14
                                    wrapMode: Text.Wrap
                                }
                            }

                            Controls.TextField {
                                id: sgdbKeyInput
                                Layout.preferredWidth: Kirigami.Units.gridUnit * 9
                                echoMode: TextInput.Password
                                text: Plasmoid.configuration.steamGridDbApiKey
                                placeholderText: i18n("API key")
                                onEditingFinished: {
                                    if (text !== Plasmoid.configuration.steamGridDbApiKey) {
                                        BigLauncherDbusAdapterInterface.setSteamGridDbApiKey(text);
                                    }
                                }
                                onActiveFocusChanged: {
                                    if (!Keyboards.KWinVirtualKeyboard.available) {
                                        return;
                                    }
                                    Keyboards.KWinVirtualKeyboard.mode = activeFocus
                                        ? Keyboards.KWinVirtualKeyboard.AnyInput
                                        : Keyboards.KWinVirtualKeyboard.Never;
                                }
                                KeyNavigation.left: pagePickerList
                                KeyNavigation.up: showHeroToggle
                                KeyNavigation.down: boldRowTitlesToggle
                            }
                        }

                        Bigscreen.SwitchDelegate {
                            id: boldRowTitlesToggle
                            Layout.fillWidth: true
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.rightMargin: Kirigami.Units.gridUnit

                            text: i18n("Bold Row Titles")
                            description: i18n("Thicker font for the row headings on the home screen")
                            checked: Plasmoid.configuration.boldRowTitles

                            KeyNavigation.left: pagePickerList
                            KeyNavigation.up: sgdbKeyInput
                            KeyNavigation.down: showWatchNextToggle

                            onToggled: BigLauncherDbusAdapterInterface.setBoldRowTitles(checked)
                        }

                        Bigscreen.SwitchDelegate {
                            id: showWatchNextToggle
                            Layout.fillWidth: true
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.rightMargin: Kirigami.Units.gridUnit

                            text: i18n("Show Continue Watching")
                            description: i18n("Media recommendations from installed apps appear in a row on the home screen")
                            checked: Plasmoid.configuration.showWatchNext

                            KeyNavigation.left: pagePickerList
                            KeyNavigation.up: boldRowTitlesToggle
                            KeyNavigation.down: showRecentToggle

                            onToggled: BigLauncherDbusAdapterInterface.setShowWatchNext(checked)
                        }

                        Bigscreen.SwitchDelegate {
                            id: showRecentToggle
                            Layout.fillWidth: true
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.rightMargin: Kirigami.Units.gridUnit

                            text: i18n("Show Recent")
                            description: i18n("Recently launched applications appear in a row on the home screen")
                            checked: Plasmoid.configuration.showRecent

                            KeyNavigation.left: pagePickerList
                            KeyNavigation.up: showWatchNextToggle
                            KeyNavigation.down: showApplicationsToggle

                            onToggled: BigLauncherDbusAdapterInterface.setShowRecent(checked)
                        }

                        Bigscreen.SwitchDelegate {
                            id: showApplicationsToggle
                            Layout.fillWidth: true
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.rightMargin: Kirigami.Units.gridUnit

                            text: i18n("Show Applications")
                            description: i18n("Non-game applications appear in a row on the home screen")
                            checked: Plasmoid.configuration.showApplications

                            KeyNavigation.left: pagePickerList
                            KeyNavigation.up: showRecentToggle
                            KeyNavigation.down: showGamesToggle

                            onToggled: BigLauncherDbusAdapterInterface.setShowApplications(checked)
                        }

                        Bigscreen.SwitchDelegate {
                            id: showGamesToggle
                            Layout.fillWidth: true
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.rightMargin: Kirigami.Units.gridUnit

                            text: i18n("Show Games")
                            description: i18n("Applications in the Game category appear in a row on the home screen")
                            checked: Plasmoid.configuration.showGames

                            KeyNavigation.left: pagePickerList
                            KeyNavigation.up: showApplicationsToggle

                            onToggled: BigLauncherDbusAdapterInterface.setShowGames(checked)
                        }

                        Item { Layout.fillHeight: true }
                    }

                    ColumnLayout {
                        id: hiddenAppsPage
                        Layout.fillHeight: true
                        Layout.fillWidth: true
                        spacing: Kirigami.Units.smallSpacing

                        property var hiddenApps: []

                        function reload() {
                            hiddenApps = Plasmoid.applicationListModel.blocklistedApplications();
                        }

                        Component.onCompleted: reload()

                        Connections {
                            target: root
                            function onVisibleChanged() {
                                if (root.visible) {
                                    hiddenAppsPage.reload();
                                }
                            }
                        }

                        Connections {
                            target: Plasmoid.applicationListModel
                            function onBlocklistChanged() {
                                hiddenAppsPage.reload();
                            }
                        }

                        Controls.Label {
                            text: i18n("Hidden Apps")
                            font.pixelSize: Bigscreen.Units.headingFontPixelSize
                            elide: Text.ElideRight
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.topMargin: Kirigami.Units.gridUnit
                            Layout.bottomMargin: Kirigami.Units.largeSpacing
                        }

                        ListView {
                            id: hiddenAppsList

                            Layout.margins: Kirigami.Units.gridUnit
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            KeyNavigation.left: pagePickerList

                            model: hiddenAppsPage.hiddenApps
                            clip: true
                            keyNavigationEnabled: true
                            spacing: Kirigami.Units.smallSpacing

                            Kirigami.Theme.inherit: false
                            Kirigami.Theme.colorSet: Kirigami.Theme.Window

                            delegate: Bigscreen.ButtonDelegate {
                                required property var modelData

                                width: hiddenAppsList.width
                                text: modelData.name
                                icon.name: modelData.icon
                                trailing: Kirigami.Icon {
                                    source: "view-visible-symbolic"
                                    implicitWidth: Kirigami.Units.iconSizes.smallMedium
                                    implicitHeight: Kirigami.Units.iconSizes.smallMedium
                                }
                                onClicked: {
                                    Plasmoid.applicationListModel.setApplicationBlocklisted(modelData.storageId, false);
                                    Bigscreen.NavigationRumble.playConfirmRumble();
                                }
                            }
                        }
                    }

                    ColumnLayout {
                        Layout.fillHeight: true
                        Layout.fillWidth: true
                        spacing: Kirigami.Units.largeSpacing

                        Controls.Label {
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.rightMargin: Kirigami.Units.gridUnit
                            Layout.topMargin: Kirigami.Units.gridUnit
                            text: i18n("Widgets")
                            font.pixelSize: Bigscreen.Units.headingFontPixelSize
                        }

                        Controls.Label {
                            Layout.fillWidth: true
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.rightMargin: Kirigami.Units.gridUnit
                            text: i18n("Browse Plasma widgets and add them beside the clock, date, weather, and application information on your home screen.")
                            wrapMode: Text.WordWrap
                            color: Kirigami.Theme.disabledTextColor
                        }

                        Bigscreen.ButtonDelegate {
                            id: browseWidgetsButton
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.rightMargin: Kirigami.Units.gridUnit
                            Layout.topMargin: Kirigami.Units.gridUnit
                            Layout.fillWidth: true

                            text: i18n("Browse Widgets")
                            description: i18n("Select a widget to preview and place it on your home screen")
                            icon.name: "plasma"
                            KeyNavigation.left: pagePickerList
                            KeyNavigation.down: widgetManagementList.count > 0 ? (root.widgetControlAt(0, "scaleButton") || browseWidgetsButton) : browseWidgetsButton
                            onClicked: {
                                root.widgetBrowserVisible = true;
                            }
                        }

                        Controls.Label {
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.rightMargin: Kirigami.Units.gridUnit
                            Layout.topMargin: Kirigami.Units.gridUnit
                            text: i18n("Widgets on your home screen")
                            font.pixelSize: Bigscreen.Units.headingFontPixelSize
                        }

                        Controls.Label {
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.rightMargin: Kirigami.Units.gridUnit
                            text: i18n("Use Move to reposition a widget on the home screen, or Remove to uninstall it.")
                            wrapMode: Text.WordWrap
                            color: Kirigami.Theme.disabledTextColor
                        }

                        Controls.Label {
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.rightMargin: Kirigami.Units.gridUnit
                            text: i18n("No widgets added")
                            visible: root.widgetApplets.length === 0
                            color: Kirigami.Theme.disabledTextColor
                        }

                        ListView {
                            id: widgetManagementList
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            Layout.leftMargin: Kirigami.Units.gridUnit
                            Layout.rightMargin: Kirigami.Units.gridUnit
                            clip: true
                            spacing: Kirigami.Units.smallSpacing
                            model: root.widgetApplets
                            keyNavigationEnabled: false
                            KeyNavigation.left: pagePickerList
                            KeyNavigation.up: browseWidgetsButton

                            delegate: ColumnLayout {
                                id: widgetManagementRow
                                required property var modelData
                                required property int index
                                property alias scaleButton: scaleWidgetButton
                                property alias moveButton: moveWidgetButton
                                property alias removeButton: removeWidgetButton
                                readonly property real widgetScale: root.widgetScaleFor(widgetManagementRow.modelData.id)
                                width: widgetManagementList.width
                                spacing: Kirigami.Units.smallSpacing

                                Controls.Label {
                                    Layout.fillWidth: true
                                    Layout.topMargin: Kirigami.Units.smallSpacing
                                    text: widgetManagementRow.modelData.title || widgetManagementRow.modelData.pluginName
                                    font.weight: Font.DemiBold
                                    elide: Text.ElideRight
                                }

                                Bigscreen.ButtonDelegate {
                                    id: scaleWidgetButton
                                    Layout.fillWidth: true
                                    text: i18n("Scale")
                                    description: i18nc("Widget scale percentage", "%1%", Math.round(widgetManagementRow.widgetScale * 100))
                                    icon.name: "zoom-symbolic"
                                    Accessible.name: i18n("Scale %1", widgetManagementRow.modelData.title || widgetManagementRow.modelData.pluginName)
                                    Keys.onLeftPressed: event => {
                                        const next = Math.max(0.5, Math.round((widgetManagementRow.widgetScale - 0.05) * 100) / 100);
                                        root.setWidgetScale(widgetManagementRow.modelData.id, next);
                                        event.accepted = true;
                                    }
                                    Keys.onRightPressed: event => {
                                        const next = Math.min(2.5, Math.round((widgetManagementRow.widgetScale + 0.05) * 100) / 100);
                                        root.setWidgetScale(widgetManagementRow.modelData.id, next);
                                        event.accepted = true;
                                    }
                                    Keys.onUpPressed: event => {
                                        if (widgetManagementRow.index === 0) {
                                            browseWidgetsButton.forceActiveFocus();
                                        } else {
                                            root.focusWidgetControl(widgetManagementRow.index - 1, "removeButton");
                                        }
                                        event.accepted = true;
                                    }
                                    Keys.onDownPressed: event => {
                                        moveWidgetButton.forceActiveFocus();
                                        event.accepted = true;
                                    }
                                    trailing: RowLayout {
                                        spacing: Kirigami.Units.smallSpacing

                                        Controls.Slider {
                                            id: widgetScaleSlider
                                            Layout.preferredWidth: Kirigami.Units.gridUnit * 14
                                            from: 0.5
                                            to: 2.5
                                            stepSize: 0.05
                                            snapMode: Controls.Slider.SnapAlways
                                            value: widgetManagementRow.widgetScale
                                            focusPolicy: Qt.NoFocus
                                            Accessible.name: scaleWidgetButton.Accessible.name
                                            onMoved: root.setWidgetScale(widgetManagementRow.modelData.id, value)
                                        }

                                        Controls.Label {
                                            Layout.preferredWidth: Kirigami.Units.gridUnit * 3
                                            horizontalAlignment: Text.AlignRight
                                            text: i18nc("Widget scale percentage", "%1%", Math.round(widgetManagementRow.widgetScale * 100))
                                            font.pixelSize: Bigscreen.Units.defaultFontPixelSize
                                        }
                                    }
                                }

                                Bigscreen.ButtonDelegate {
                                    id: moveWidgetButton
                                    Layout.fillWidth: true
                                    text: i18n("Move")
                                    icon.name: "transform-move"
                                    Accessible.name: i18n("Move %1 on the home screen", widgetManagementRow.modelData.title || widgetManagementRow.modelData.pluginName)
                                    onClicked: root.moveWidget(widgetManagementRow.modelData, widgetManagementRow.index)
                                    Keys.onUpPressed: event => {
                                        scaleWidgetButton.forceActiveFocus();
                                        event.accepted = true;
                                    }
                                    Keys.onDownPressed: event => {
                                        removeWidgetButton.forceActiveFocus();
                                        event.accepted = true;
                                    }
                                }

                                Bigscreen.ButtonDelegate {
                                    id: removeWidgetButton
                                    Layout.fillWidth: true
                                    text: i18n("Remove")
                                    icon.name: "list-remove-symbolic"
                                    Accessible.name: i18n("Remove %1", widgetManagementRow.modelData.title || widgetManagementRow.modelData.pluginName)
                                    onClicked: root.removeWidget(widgetManagementRow.modelData, widgetManagementRow.index)
                                    Keys.onUpPressed: event => {
                                        moveWidgetButton.forceActiveFocus();
                                        event.accepted = true;
                                    }
                                    Keys.onDownPressed: event => {
                                        root.focusWidgetControl(widgetManagementRow.index + 1, "scaleButton");
                                        event.accepted = true;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        WidgetBrowser {
            id: widgetBrowser
            anchors.fill: parent
            z: 1
            visible: root.widgetBrowserVisible
            containment: Plasmoid.containment

            onBackRequested: {
                root.widgetBrowserVisible = false;
                browseWidgetsButton.forceActiveFocus();
            }
            onWidgetSelected: pluginName => {
                root.widgetBrowserVisible = false;
                root.widgetPlacementRequested(pluginName);
            }
        }
    }
}
