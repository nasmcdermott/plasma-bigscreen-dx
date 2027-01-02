// SPDX-FileCopyrightText: 2026 Devin Lin <devin@kde.org>
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as QQC2

import org.kde.kirigami as Kirigami
import org.kde.plasma.private.shell
import org.kde.bigscreen as Bigscreen
import org.kde.bigscreen.ui as BigscreenUI

Item {
    id: root

    required property var containment
    signal backRequested()
    signal widgetSelected(string pluginName)

    function setSearchText(text) {
        searchField.text = text;
        widgetExplorer.widgetsModel.searchTerm = text;
        widgetList.currentIndex = widgetList.count > 0 ? 0 : -1;
    }

    function focusFirstWidget() {
        if (widgetList.count > 0) {
            widgetList.currentIndex = Math.max(0, widgetList.currentIndex);
            widgetList.forceActiveFocus();
        } else {
            searchField.forceActiveFocus();
        }
    }

    function selectCurrentWidget() {
        if (widgetList.currentIndex < 0 || widgetList.currentIndex >= widgetList.count) {
            return;
        }

        const applet = widgetList.currentItem;
        if (applet && applet.enabled) {
            widgetSelected(applet.pluginName);
            widgetExplorer.addApplet(applet.pluginName);
        }
    }

    BigscreenUI.BackHandler.enabled: root.visible
    BigscreenUI.BackHandler.onActivated: root.backRequested()

    WidgetExplorer {
        id: widgetExplorer
        containment: root.containment
    }

    Rectangle {
        anchors.fill: parent
        color: Kirigami.Theme.backgroundColor
    }

    // Keep clicks on the browser surface from reaching the overlay's outside-click closer.
    MouseArea {
        anchors.fill: parent
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: Kirigami.Units.gridUnit * 3
        spacing: Kirigami.Units.gridUnit

        RowLayout {
            Layout.fillWidth: true
            spacing: Kirigami.Units.gridUnit

            Bigscreen.ButtonDelegate {
                id: backButton
                text: i18n("Back")
                icon.name: "go-previous-symbolic"
                onClicked: root.backRequested()
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: Kirigami.Units.smallSpacing

                Kirigami.Heading {
                    Layout.fillWidth: true
                    text: i18n("Widgets")
                    level: 1
                }

                QQC2.Label {
                    Layout.fillWidth: true
                    text: i18n("Select a widget, then move its preview anywhere above the rows on your home screen")
                    color: Kirigami.Theme.disabledTextColor
                }
            }
        }

        QQC2.TextField {
            id: searchField
            Layout.fillWidth: true
            placeholderText: i18n("Search widgets…")
            Accessible.name: i18n("Search widgets")
            inputMethodHints: Qt.ImhNoPredictiveText

            onTextChanged: {
                widgetExplorer.widgetsModel.searchTerm = text;
                widgetList.currentIndex = widgetList.count > 0 ? 0 : -1;
            }

            KeyNavigation.down: widgetList
            KeyNavigation.up: backButton
        }

        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

            ListView {
                id: widgetList
                anchors.fill: parent
                clip: true
                spacing: Kirigami.Units.smallSpacing
                model: widgetExplorer.widgetsModel
                currentIndex: count > 0 ? 0 : -1
                keyNavigationEnabled: false
                highlightMoveDuration: 0

                onCountChanged: {
                    if (count === 0) {
                        currentIndex = -1;
                    } else if (currentIndex < 0 || currentIndex >= count) {
                        currentIndex = 0;
                    }
                }
                boundsBehavior: Flickable.StopAtBounds

                function moveCurrentIndex(delta) {
                    if (count === 0) {
                        return;
                    }
                    currentIndex = Math.max(0, Math.min(count - 1, currentIndex + delta));
                    positionViewAtIndex(currentIndex, ListView.Contain);
                    // Keep the focused row on screen immediately even when
                    // holding the remote D-pad; no delayed scroll animation.
                    const item = itemAtIndex(currentIndex);
                    if (item) {
                        const itemTop = item.y;
                        const margin = Math.min(Kirigami.Units.gridUnit, height / 4);
                        if (itemTop < contentY + margin) {
                            contentY = Math.max(0, Math.min(Math.max(0, contentHeight - height), itemTop - margin));
                        } else if (itemTop + item.height > contentY + height - margin) {
                            contentY = Math.max(0, Math.min(Math.max(0, contentHeight - height), itemTop + item.height - height + margin));
                        }
                    }
                }

                Keys.onUpPressed: event => {
                    if (currentIndex <= 0) {
                        searchField.forceActiveFocus();
                    } else {
                        moveCurrentIndex(-1);
                    }
                    event.accepted = true;
                }
                Keys.onDownPressed: event => {
                    moveCurrentIndex(1);
                    event.accepted = true;
                }
                Keys.onReturnPressed: event => {
                    root.selectCurrentWidget();
                    event.accepted = true;
                }
                Keys.onEnterPressed: event => {
                    root.selectCurrentWidget();
                    event.accepted = true;
                }
                Keys.onPressed: event => {
                    if (event.key === Qt.Key_Escape || event.key === Qt.Key_Back) {
                        root.backRequested();
                        event.accepted = true;
                    }
                }

                delegate: Bigscreen.ButtonDelegate {
                    id: widgetDelegate
                    required property int index
                    required property string pluginName
                    required property string name
                    required property string description
                    required property var decoration
                    required property bool isSupported
                    required property string unsupportedMessage

                    width: ListView.view.width
                    text: name
                    description: isSupported ? description : unsupportedMessage
                    leading: Kirigami.Icon {
                        source: widgetDelegate.decoration
                        color: widgetDelegate.focusBackgroundActive ? widgetDelegate.focusContentColor : Kirigami.Theme.textColor
                        isMask: widgetDelegate.focusBrightAccent && Bigscreen.IconUtils.isMonochrome(widgetDelegate.decoration)
                        implicitWidth: Kirigami.Units.iconSizes.large
                        implicitHeight: Kirigami.Units.iconSizes.large
                    }
                    enabled: isSupported
                    highlighted: ListView.isCurrentItem
                    onClicked: {
                        widgetList.currentIndex = index;
                        root.selectCurrentWidget();
                    }
                    KeyNavigation.up: index === 0 ? searchField : null
                    Keys.onUpPressed: event => {
                        if (index === 0) {
                            searchField.forceActiveFocus();
                        } else {
                            widgetList.moveCurrentIndex(-1);
                            widgetList.forceActiveFocus();
                        }
                        event.accepted = true;
                    }
                    Keys.onDownPressed: event => {
                        widgetList.moveCurrentIndex(1);
                        widgetList.forceActiveFocus();
                        event.accepted = true;
                    }
                }

                QQC2.Label {
                    anchors.centerIn: parent
                    visible: widgetList.count === 0
                    text: i18n("No widgets found")
                    color: Kirigami.Theme.disabledTextColor
                }
            }
        }

        QQC2.Label {
            Layout.fillWidth: true
            text: i18n("Browse with the arrow keys or D-pad · Enter / A to select · Back / B to return")
            horizontalAlignment: Text.AlignHCenter
            color: Kirigami.Theme.disabledTextColor
        }
    }

    onVisibleChanged: {
        if (visible) {
            widgetExplorer.widgetsModel.searchTerm = searchField.text;
            focusFirstWidget();
        }
    }

    Component.onCompleted: {
        widgetExplorer.widgetsModel.searchTerm = "";
    }
}
