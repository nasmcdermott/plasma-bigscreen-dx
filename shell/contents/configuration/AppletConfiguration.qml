/*
    SPDX-FileCopyrightText: 2013 Marco Martin <mart@kde.org>
    SPDX-FileCopyrightText: 2020 Nicolas Fella <nicolas.fella@gmx.de>
    SPDX-FileCopyrightText: 2020 Carl Schwan <carlschwan@gmx.org>
    SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors

    SPDX-License-Identifier: GPL-2.0-or-later
*/

import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import QtQuick.Window

import org.kde.kirigami as Kirigami
import org.kde.plasma.configuration
import org.kde.plasma.plasmoid
import org.kde.bigscreen as Bigscreen
import org.kde.bigscreen.ui as BigscreenUI

Rectangle {
    id: root

    implicitWidth: Screen.width
    implicitHeight: Screen.height
    color: Kirigami.Theme.backgroundColor

    LayoutMirroring.enabled: Application.layoutDirection === Qt.RightToLeft
    LayoutMirroring.childrenInherit: true

    property bool isContainment: false

    // Kept for the Bigscreen wallpaper selector (ContainmentConfiguration.qml),
    // which historically sized and hid the internal container through this.
    property Item internalDialog: Item {
        visible: false
        width: 0
        height: 0
    }

    property ConfigModel globalConfigModel: globalAppletConfigModel

    property url currentSource
    property bool wasConfigurationChangedSignalSent: false
    property int currentCategoryIndex: -1
    property var categoryItems: []
    property int pendingCategoryIndex: -1
    property bool suppressCategoryOpen: false
    property string errorMessage: i18nd("org.kde.plasma.bigscreen", "Unable to load this settings page.")

    readonly property Item focusedItem: Window.activeFocusItem
    readonly property bool focusInRoot: !!focusedItem && focusedItem !== root && focusedItem !== appContainer && root.isDescendant(focusedItem, root)
    readonly property bool inAdjustableControl: root.isAdjustableItem(focusedItem)
    readonly property bool inTextEditing: root.isTextEditingItem(focusedItem)
    readonly property bool navEnabled: !root.isContainment && !messageDialog.visible && root.focusInRoot

    ConfigModel {
        id: globalAppletConfigModel
    }

    function isDescendant(item, ancestor) {
        let current = item;
        while (current) {
            if (current === ancestor) {
                return true;
            }
            current = current.parent;
        }
        return false;
    }

    function isVisibleChain(item) {
        let current = item;
        while (current) {
            if (!current.visible || !current.enabled || current.opacity <= 0.01) {
                return false;
            }
            if (current === root || current === appContainer) {
                return true;
            }
            current = current.parent;
        }
        return false;
    }

    function isFocusableItem(item) {
        if (!(item instanceof Item)) {
            return false;
        }
        if (item.focusPolicy === Qt.NoFocus) {
            return false;
        }
        if (item instanceof Flickable) {
            return false;
        }
        if (item instanceof TextInput || item instanceof TextEdit) {
            // Internal editors of TextField/SpinBox are reached through their
            // owning control; avoid making them separate tab stops.
            let parent = item.parent;
            while (parent && parent !== root && parent !== appContainer) {
                if (parent instanceof QQC2.TextField || parent instanceof QQC2.TextArea
                        || parent instanceof QQC2.SpinBox || parent instanceof QQC2.ComboBox) {
                    return false;
                }
                parent = parent.parent;
            }
        }
        return true;
    }

    function isAdjustableItem(item) {
        let current = item;
        while (current && current !== root) {
            if (current instanceof QQC2.Slider || current instanceof QQC2.RangeSlider
                    || current instanceof QQC2.SpinBox || current instanceof QQC2.ComboBox
                    || current instanceof QQC2.Dial
                    || current instanceof TextInput || current instanceof TextEdit) {
                return true;
            }
            current = current.parent;
        }
        return false;
    }

    function isTextEditingItem(item) {
        let current = item;
        while (current && current !== root) {
            if (current instanceof TextInput || current instanceof TextEdit
                    || current instanceof QQC2.TextField || current instanceof QQC2.TextArea) {
                return true;
            }
            current = current.parent;
        }
        return false;
    }

    function collectFocusable(item, out) {
        if (!item || !(item instanceof Item)) {
            return;
        }
        if (!item.visible || !item.enabled || item.opacity <= 0.01) {
            return;
        }
        if (item === dummyInternalDialog) {
            return;
        }
        if (root.isFocusableItem(item)) {
            out.push(item);
        }
        const children = item.children;
        for (let i = 0; i < children.length; ++i) {
            collectFocusable(children[i], out);
        }
    }

    function focusableItems(container) {
        const all = [];
        root.collectFocusable(container ? container : appContainer, all);
        const result = [];
        for (let i = 0; i < all.length; ++i) {
            const item = all[i];
            if (!root.isVisibleChain(item)) {
                continue;
            }
            let hasCandidateDescendant = false;
            for (let j = 0; j < all.length; ++j) {
                if (i !== j && root.isDescendant(all[j], item)) {
                    hasCandidateDescendant = true;
                    break;
                }
            }
            if (!hasCandidateDescendant) {
                result.push(item);
            }
        }
        return result;
    }

    function centerOf(item) {
        const point = item.mapToItem(root, item.width / 2, item.height / 2);
        return { x: point.x, y: point.y };
    }

    function moveFocus(direction) {
        if (!root.navEnabled) {
            return false;
        }
        const candidates = root.focusableItems(appContainer);
        if (candidates.length === 0) {
            return false;
        }
        let current = root.focusedItem;
        if (!current || !root.isDescendant(current, root)) {
            candidates[0].forceActiveFocus();
            return true;
        }
        if (candidates.indexOf(current) === -1) {
            for (let i = 0; i < candidates.length; ++i) {
                if (root.isDescendant(current, candidates[i])) {
                    current = candidates[i];
                    break;
                }
            }
        }
        const from = root.centerOf(current);
        let best = null;
        let bestScore = Infinity;
        for (let i = 0; i < candidates.length; ++i) {
            const candidate = candidates[i];
            if (candidate === current) {
                continue;
            }
            const to = root.centerOf(candidate);
            const dx = to.x - from.x;
            const dy = to.y - from.y;
            let primary = 0;
            let perpendicular = 0;
            if (direction === "up") {
                primary = -dy;
                perpendicular = Math.abs(dx);
            } else if (direction === "down") {
                primary = dy;
                perpendicular = Math.abs(dx);
            } else if (direction === "left") {
                primary = -dx;
                perpendicular = Math.abs(dy);
            } else if (direction === "right") {
                primary = dx;
                perpendicular = Math.abs(dy);
            }
            if (primary <= 4) {
                continue;
            }
            // Prefer the nearest control in the requested direction, with a
            // perpendicular penalty so vertically stacked form fields win over
            // distant footer buttons and vice versa.
            const score = primary + perpendicular * 2.0;
            if (score < bestScore) {
                bestScore = score;
                best = candidate;
            }
        }
        if (best) {
            best.forceActiveFocus();
            root.ensureItemVisible(best);
            return true;
        }
        return false;
    }

    function ensureItemVisible(item) {
        if (!item) {
            return;
        }
        let current = item;
        while (current && current !== root) {
            if (current instanceof Flickable && current.height > 0 && current.contentHeight > current.height + 1) {
                const pos = item.mapToItem(current.contentItem, item.width / 2, item.height / 2);
                const margin = Math.min(Kirigami.Units.gridUnit * 2, current.height / 4);
                let newY = current.contentY;
                if (pos.y < current.contentY + margin) {
                    newY = pos.y - margin;
                } else if (pos.y > current.contentY + current.height - margin) {
                    newY = pos.y - current.height + margin;
                }
                const maxY = Math.max(0, current.contentHeight - current.height);
                newY = Math.max(0, Math.min(maxY, newY));
                if (newY !== current.contentY) {
                    current.contentY = newY;
                }
            }
            current = current.parent;
        }
    }

    function activateFocusedItem() {
        if (!root.navEnabled || root.inTextEditing) {
            return false;
        }
        const item = root.focusedItem;
        if (!item) {
            return false;
        }
        if (item instanceof QQC2.ComboBox) {
            if (item.popup && typeof item.popup.open === "function") {
                item.popup.open();
                return true;
            }
        }
        if (typeof item.click === "function") {
            item.click();
            return true;
        }
        if (typeof item.activated === "function") {
            item.activated();
            return true;
        }
        return false;
    }

    function setupWindow() {
        if (typeof configDialog === "undefined" || !configDialog) {
            return;
        }
        configDialog.flags = Qt.Window | Qt.FramelessWindowHint;
        configDialog.width = Screen.width;
        configDialog.height = Screen.height;
        configDialog.visibility = Window.FullScreen;
        configDialog.requestActivate();
    }

    function refreshCategories() {
        const model = root.isContainment ? root.globalConfigModel : (configDialog.configModel ? configDialog.configModel : root.globalConfigModel);
        const items = [];
        if (model) {
            for (let i = 0; i < model.count; ++i) {
                const item = model.get(i);
                if (!item) {
                    continue;
                }
                if (!root.isContainment && item.visible === false) {
                    continue;
                }
                items.push(item);
            }
        }
        root.categoryItems = items;
    }

    function sourceKey(item) {
        if (!item) {
            return "";
        }
        if (item.configUiModule && item.configUiComponent) {
            return String(item.configUiModule) + String(item.configUiComponent);
        }
        return String(item.source || "");
    }

    function connectPageSignals(page) {
        if (!page) {
            return;
        }
        const config = Plasmoid.configuration;
        const keys = config.keys();
        for (let i = 0; i < keys.length; ++i) {
            const changedSignal = page["cfg_" + keys[i] + "Changed"];
            if (changedSignal) {
                changedSignal.connect(root.settingValueChanged);
            }
        }
        if (page.configurationChanged) {
            page.configurationChanged.connect(() => {
                root.wasConfigurationChangedSignalSent = true;
                root.settingValueChanged();
            });
        }
        if (page.unsavedChangesChanged) {
            page.unsavedChangesChanged.connect(root.settingValueChanged);
        }
    }

    function valuesDiffer(a, b) {
        if (a === b) {
            return false;
        }
        if (a === null || a === undefined || b === null || b === undefined) {
            return true;
        }
        if (typeof a === "object" || typeof b === "object") {
            try {
                return JSON.stringify(a) !== JSON.stringify(b);
            } catch (error) {
                return String(a) !== String(b);
            }
        }
        return String(a) !== String(b);
    }

    function isConfigurationChanged() {
        const config = Plasmoid.configuration;
        const page = pageStack.currentItem;
        if (!page) {
            return false;
        }
        const keys = config.keys();
        for (let i = 0; i < keys.length; ++i) {
            const cfgKey = "cfg_" + keys[i];
            if ((cfgKey in page) && root.valuesDiffer(config[keys[i]], page[cfgKey])) {
                return true;
            }
        }
        return false;
    }

    function settingValueChanged() {
        applyButton.enabled = root.wasConfigurationChangedSignalSent
            || root.isConfigurationChanged()
            || (pageStack.currentItem ? pageStack.currentItem.unsavedChanges === true : false);
    }

    function saveConfig() {
        const config = Plasmoid.configuration;
        const page = pageStack.currentItem;
        if (page && typeof page.saveConfig === "function") {
            page.saveConfig();
        }
        if (page) {
            const keys = config.keys();
            for (let i = 0; i < keys.length; ++i) {
                const cfgKey = "cfg_" + keys[i];
                if (cfgKey in page) {
                    config[keys[i]] = page[cfgKey];
                }
            }
        }
        config.writeConfig();
    }

    function closing() {
        if (applyButton.enabled) {
            root.pendingCategoryIndex = -1;
            root.suppressCategoryOpen = true;
            messageDialog.open();
            return false;
        }
        return true;
    }

    function openCategory(index) {
        const item = root.categoryItems[index];
        if (!item) {
            return;
        }
        root.currentCategoryIndex = index;
        root.currentSource = root.sourceKey(item);
        root.suppressCategoryOpen = false;

        const config = Plasmoid.configuration;
        const props = { "title": item.name || "" };
        if (config && typeof config.keys === "function") {
            const keys = config.keys();
            for (let i = 0; i < keys.length; ++i) {
                props["cfg_" + keys[i]] = config[keys[i]];
            }
        }

        let newItem = null;
        if (item.configUiModule && item.configUiComponent) {
            const component = Qt.createComponent(item.configUiModule, item.configUiComponent);
            if (component && component.status === Component.Ready) {
                newItem = root.pushReplace(component, props);
            } else {
                console.warn("AppletConfiguration: cannot load config UI", item.configUiModule, item.configUiComponent);
            }
        } else if (item.source) {
            newItem = root.pushReplace(Qt.resolvedUrl(item.source), props);
        }
        if (!newItem) {
            newItem = root.pushReplace(errorPageComponent, { "title": item.name || "", "message": root.errorMessage });
        }

        applyButton.enabled = false;
        root.wasConfigurationChangedSignalSent = false;
        root.connectPageSignals(newItem);
        if (outerFlickable) {
            outerFlickable.contentY = 0;
        }
        if (pageStack.currentItem) {
            pageStack.currentItem.width = pageStack.width;
            pageStack.currentItem.height = pageStack.height;
        }
        if (categoryList) {
            categoryList.currentIndex = index;
        }
    }

    function pushReplace(item, props) {
        if (pageStack.depth === 0) {
            return pageStack.push(item, props);
        }
        return pageStack.replace(item, props);
    }

    function categoryFocused(index) {
        if (root.suppressCategoryOpen || index < 0 || index >= root.categoryItems.length) {
            return;
        }
        if (applyButton.enabled && index !== root.currentCategoryIndex) {
            root.pendingCategoryIndex = index;
            root.suppressCategoryOpen = true;
            messageDialog.open();
            return;
        }
        if (index !== root.currentCategoryIndex || !pageStack.currentItem) {
            root.openCategory(index);
        }
    }

    function openCategoryFromClick(index) {
        if (root.suppressCategoryOpen) {
            return;
        }
        if (applyButton.enabled && index !== root.currentCategoryIndex) {
            root.pendingCategoryIndex = index;
            root.suppressCategoryOpen = true;
            messageDialog.open();
            return;
        }
        root.openCategory(index);
        Qt.callLater(root.focusFirstPageControl);
    }

    function focusFirstPageControl() {
        const controls = root.focusableItems(pageStack);
        if (controls.length > 0) {
            controls[0].forceActiveFocus();
            root.ensureItemVisible(controls[0]);
        } else if (pageStack.currentItem) {
            pageStack.currentItem.forceActiveFocus();
        }
    }

    function focusCategory(index) {
        const delegate = categoryList.itemAtIndex(index);
        if (delegate) {
            delegate.forceActiveFocus();
        } else if (categoryList.currentItem) {
            categoryList.currentItem.forceActiveFocus();
        }
    }

    function finishDiscard() {
        const targetIndex = root.pendingCategoryIndex;
        root.pendingCategoryIndex = -1;
        root.suppressCategoryOpen = false;
        root.wasConfigurationChangedSignalSent = false;
        applyButton.enabled = false;
        if (targetIndex >= 0) {
            root.openCategory(targetIndex);
            root.focusCategory(targetIndex);
        } else {
            configDialog.close();
        }
    }

    function applyConfig() {
        root.saveConfig();
        root.wasConfigurationChangedSignalSent = false;
        applyButton.enabled = false;
    }

    function finishApply() {
        const targetIndex = root.pendingCategoryIndex;
        root.pendingCategoryIndex = -1;
        root.suppressCategoryOpen = false;
        applyButton.enabled = false;
        root.saveConfig();
        root.wasConfigurationChangedSignalSent = false;
        if (targetIndex >= 0) {
            root.openCategory(targetIndex);
            root.focusCategory(targetIndex);
        } else {
            configDialog.close();
        }
    }

    function cancel() {
        if (root.closing()) {
            configDialog.close();
        }
    }

    Component.onCompleted: {
        root.setupWindow();
        if (root.isContainment) {
            return;
        }
        root.refreshCategories();
        if (root.categoryItems.length > 0) {
            root.openCategory(0);
            Qt.callLater(() => {
                if (!root.categoryList || !root.categoryList.currentItem) {
                    return;
                }
                root.categoryList.currentItem.forceActiveFocus();
            });
        } else {
            Qt.callLater(() => okButton.forceActiveFocus());
        }
    }

    Timer {
        id: returnHomeTimer
        interval: 80
        repeat: false
        onTriggered: Bigscreen.Global.requestHomeFocus()
    }

    Connections {
        target: configDialog

        function onClosing(event) {
            const accepted = root.closing();
            event.accepted = accepted;
            if (accepted) {
                returnHomeTimer.restart();
            }
        }
    }

    Connections {
        target: root.Window.window
        enabled: target !== null

        function onActiveFocusItemChanged() {
            Qt.callLater(() => root.ensureItemVisible(root.focusedItem));
        }
    }

    // Direction shortcuts give every widget config page the same remote
    // behaviour: Up/Down moves between form controls, Left/Right moves to the
    // category column unless the focused control itself uses them for values.
    Shortcut {
        sequence: "Up"
        context: Qt.WindowShortcut
        enabled: root.navEnabled
        onActivated: root.moveFocus("up")
    }
    Shortcut {
        sequence: "Down"
        context: Qt.WindowShortcut
        enabled: root.navEnabled
        onActivated: root.moveFocus("down")
    }
    Shortcut {
        sequence: "Left"
        context: Qt.WindowShortcut
        enabled: root.navEnabled && !root.inAdjustableControl
        onActivated: root.moveFocus("left")
    }
    Shortcut {
        sequence: "Right"
        context: Qt.WindowShortcut
        enabled: root.navEnabled && !root.inAdjustableControl
        onActivated: root.moveFocus("right")
    }
    Shortcut {
        sequence: "Return"
        context: Qt.WindowShortcut
        enabled: root.navEnabled && !root.inTextEditing
        onActivated: root.activateFocusedItem()
    }
    Shortcut {
        sequence: "Enter"
        context: Qt.WindowShortcut
        enabled: root.navEnabled && !root.inTextEditing
        onActivated: root.activateFocusedItem()
    }
    Shortcut {
        sequence: "Escape"
        context: Qt.WindowShortcut
        enabled: root.navEnabled
        onActivated: root.cancel()
    }

    BigscreenUI.BackHandler.enabled: !root.isContainment
    BigscreenUI.BackHandler.onActivated: root.cancel()

    Component {
        id: errorPageComponent
        Item {
            property string title: ""
            property string message: ""
            implicitHeight: Kirigami.Units.gridUnit * 8
            QQC2.Label {
                anchors.centerIn: parent
                width: parent.width * 0.8
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.Wrap
                text: message || i18nd("org.kde.plasma.bigscreen", "This widget does not provide a settings page.")
                color: Kirigami.Theme.textColor
            }
        }
    }

    Item {
        id: dummyInternalDialog
        visible: false
        width: 0
        height: 0
    }

    Item {
        id: appContainer
        anchors.fill: parent
        visible: !root.isContainment

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: Kirigami.Units.gridUnit * 2
            spacing: Kirigami.Units.largeSpacing

            RowLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: Kirigami.Units.gridUnit * 2

                Rectangle {
                    Layout.fillHeight: true
                    Layout.preferredWidth: Kirigami.Units.gridUnit * 16
                    Layout.maximumWidth: Kirigami.Units.gridUnit * 18
                    visible: root.categoryItems.length > 1
                    radius: Kirigami.Units.cornerRadius
                    color: Kirigami.Theme.alternateBackgroundColor

                    ListView {
                        id: categoryList
                        anchors.fill: parent
                        anchors.margins: Kirigami.Units.smallSpacing
                        clip: true
                        spacing: Kirigami.Units.smallSpacing
                        model: root.categoryItems
                        keyNavigationEnabled: false
                        focus: false
                        delegate: ConfigCategoryDelegate {
                            width: ListView.view ? ListView.view.width : 0
                            selected: index === root.currentCategoryIndex
                            onActivated: root.openCategoryFromClick(index)
                            onActiveFocusChanged: {
                                if (activeFocus) {
                                    root.categoryFocused(index);
                                }
                            }
                        }
                    }
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    spacing: Kirigami.Units.largeSpacing

                    Kirigami.Heading {
                        Layout.fillWidth: true
                        level: 1
                        text: pageStack.currentItem && pageStack.currentItem.title
                            ? pageStack.currentItem.title
                            : (root.categoryItems.length > 0 && root.categoryItems[root.currentCategoryIndex]
                                ? root.categoryItems[root.currentCategoryIndex].name : "")
                        color: Kirigami.Theme.textColor
                    }

                    QQC2.ScrollView {
                        id: pageScroll
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        background: Rectangle {
                            color: Kirigami.Theme.backgroundColor
                            radius: Kirigami.Units.cornerRadius
                        }
                        QQC2.ScrollBar.horizontal.policy: QQC2.ScrollBar.AlwaysOff

                        Flickable {
                            id: outerFlickable
                            anchors.fill: parent
                            anchors.margins: Kirigami.Units.gridUnit
                            contentWidth: width
                            contentHeight: pageColumn.height
                            boundsBehavior: Flickable.StopAtBounds
                            clip: true

                            ColumnLayout {
                                id: pageColumn
                                width: outerFlickable.width
                                height: Math.max(implicitHeight, outerFlickable.height)
                                spacing: Kirigami.Units.largeSpacing / 2

                                QQC2.StackView {
                                    id: pageStack
                                    property string title: ""
                                    Layout.fillWidth: true
                                    Layout.fillHeight: true
                                    implicitWidth: Math.max(currentItem
                                        ? Math.max(currentItem.Layout.minimumWidth, currentItem.Layout.preferredWidth, currentItem.implicitWidth)
                                        : 0, Kirigami.Units.gridUnit * 15)
                                    implicitHeight: Math.max(currentItem
                                        ? Math.max(currentItem.Layout.minimumHeight, currentItem.Layout.preferredHeight, currentItem.implicitHeight)
                                        : 0, Kirigami.Units.gridUnit * 15)
                                    clip: true

                                    onCurrentItemChanged: {
                                        if (currentItem) {
                                            root.connectPageSignals(currentItem);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: Kirigami.Units.mediumSpacing

                Item {
                    Layout.fillWidth: true
                }

                Bigscreen.Button {
                    id: okButton
                    focusPolicy: Qt.StrongFocus
                    icon.name: "dialog-ok"
                    text: i18nd("org.kde.plasma.bigscreen", "OK")
                    onClicked: {
                        root.pendingCategoryIndex = -1;
                        root.finishApply();
                    }
                }
                Bigscreen.Button {
                    id: applyButton
                    focusPolicy: Qt.StrongFocus
                    enabled: false
                    icon.name: "dialog-ok-apply"
                    text: i18nd("org.kde.plasma.bigscreen", "Apply")
                    visible: pageStack.currentItem !== null
                    onClicked: root.applyConfig()
                }
                Bigscreen.Button {
                    id: cancelButton
                    focusPolicy: Qt.StrongFocus
                    icon.name: "dialog-cancel"
                    text: i18nd("org.kde.plasma.bigscreen", "Cancel")
                    onClicked: root.cancel()
                }
            }
        }
    }

    Bigscreen.Dialog {
        id: messageDialog

        property var targetItem: null
        title: i18nd("org.kde.plasma.bigscreen", "Apply Settings")
        modal: true
        standardButtons: QQC2.DialogButtonBox.Apply | QQC2.DialogButtonBox.Discard | QQC2.DialogButtonBox.Cancel

        contentItem: QQC2.Label {
            text: i18nd("org.kde.plasma.bigscreen", "The current page has unsaved changes. Apply the changes or discard them?")
            wrapMode: Text.Wrap
        }

        onApplied: {
            messageDialog.close();
            root.finishApply();
        }
        onDiscarded: {
            messageDialog.close();
            root.finishDiscard();
        }

        Connections {
            target: messageDialog
            function onRejected() {
                const targetIndex = root.pendingCategoryIndex;
                root.pendingCategoryIndex = -1;
                root.suppressCategoryOpen = false;
                Qt.callLater(() => {
                    if (targetIndex < 0) {
                        root.focusCategory(root.currentCategoryIndex);
                    } else {
                        root.focusCategory(root.currentCategoryIndex);
                    }
                });
            }
        }
    }
}
