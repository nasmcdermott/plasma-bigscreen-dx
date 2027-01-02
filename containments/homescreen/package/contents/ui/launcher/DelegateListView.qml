 /*
  * SPDX-FileCopyrightText: 2022 Aditya Mehra <aix.m@outlook.com>
  * SPDX-FileCopyrightText: 2020 Marco Martin <mart@kde.org>
  *
  * SPDX-License-Identifier: GPL-2.0-or-later
  */

import QtQuick
import QtQuick.Layouts
import QtQuick.Window
import QtQuick.Controls as Controls
import org.kde.kirigami as Kirigami
import org.kde.bigscreen.shell as BigscreenShell
import org.kde.bigscreen as Bigscreen
import org.kde.plasma.plasmoid

FocusScope {
    id: root
    signal activated

    property string title

    property alias view: view
    property alias delegate: view.delegate
    property alias model: view.model
    property alias currentIndex: view.currentIndex
    property alias currentItem: view.currentItem
    property alias count: view.count
    property bool titleVisible: true

    Layout.fillWidth: true
    implicitHeight: view.implicitHeight + header.implicitHeight

    // Proportionally increase or decrease the # of columns
    property real columnOffset: 0

    property real cardAspectRatio: 0.625

    property real columns: {
        if (view.Window && view.Window.window) {
            var v = 5.5;
            switch (true) {
                case (view.Window.window.width <= 1280 && view.Window.window.width > 1024):
                    v = 4.5;
                    break;
                case (view.Window.window.width <= 1024 && view.Window.window.width > 800):
                    v = 3.5;
                    break;
                case (view.Window.window.width <= 800):
                    v = 2.5;
                    break;
            }
            return Math.max(1.5, v + columnOffset);
        } else {
            return 1; // or any default value you prefer ( != 0 )
        }
    }


    property alias cellWidth: view.cellWidth
    property alias cellHeight: view.cellHeight
    property alias cardWidth: view.cardWidth
    property alias cardHeight: view.cardHeight
    readonly property real screenRatio: view.Window.window ? view.Window.window.width / view.Window.window.height : 1.6

    property Item navigationUp
    property Item navigationDown

    // Move focus to the adjacent row. Used by keyboard navigation and by the
    // mouse wheel when a rail is already at its horizontal boundary.
    function moveVertical(direction) {
        const target = direction > 0 ? root.navigationDown : root.navigationUp;
        if (!target) {
            return false;
        }
        Bigscreen.NavigationSoundEffects.playMovingSound();
        Bigscreen.NavigationRumble.playNavigationRumble();
        target.forceActiveFocus();
        return true;
    }

    // Pick the current delegate (or the first one if the model reset) and
    // hand real active focus to it, descending into wrapper delegates.
    function rehomeFocus() {
        if (count <= 0) {
            root.forceActiveFocus();
            return;
        }
        if (currentIndex < 0 || currentIndex >= count || !currentItem) {
            view.currentIndex = Math.max(0, Math.min(count - 1, 0));
        }
        root.forceActiveFocus();
        if (!currentItem) {
            view.positionViewAtIndex(view.currentIndex, ListView.Contain);
            if (view.currentItem) {
                view.currentItem.forceActiveFocus();
                if (typeof view.currentItem.rehomeFocus === "function") {
                    view.currentItem.rehomeFocus();
                }
            }
            return;
        }
        currentItem.forceActiveFocus();
        if (typeof currentItem.rehomeFocus === "function") {
            currentItem.rehomeFocus();
        }
    }

    onActiveFocusChanged: {
        if (!activeFocus) return;
        view.currentIndexChanged();
        if (!currentItem) return;
        currentItem.forceActiveFocus();
    }

    // Feed publishers can reset their model any time (e.g. while a launched
    // app runs), destroying the delegate that held focus. Re-acquire a
    // current item so the row keeps handling keys instead of going dead.
    onCountChanged: {
        if (root.activeFocus && !currentItem && count > 0) {
            view.currentIndex = 0;
        }
    }

    Kirigami.Heading {
        id: header
        anchors {
            left: parent.left
            right: parent.right
            top: parent.top
        }
        text: title
        font.pixelSize: 30
        // Row-title weight setting (see "Bold Row Titles" in settings)
        font.weight: Plasmoid.configuration.boldRowTitles ? Font.DemiBold : Font.Light
        color: 'white'
        visible: root.titleVisible
    }

    ListView {
        id: view
        property var listView: view
        // The app-wide WheelScroller must leave this rail to the QML handler
        // below so wheel movement also updates selection/focus and the hero.
        property bool customWheelScroll: true
        property real wheelAccumulator: 0
        anchors {
            left: parent.left
            right: parent.right
            top: header.baseline
            bottom: parent.bottom
            topMargin: Kirigami.Units.largeSpacing * 2
        }

        // The title and subtitle go underneath the card
        readonly property int cellWidth: Math.round(root.width / columns)
        readonly property int cardWidth: cellWidth - Kirigami.Units.gridUnit
        readonly property int cardHeight: Math.round(cardWidth * root.cardAspectRatio)
        readonly property int cellHeight: cardHeight + Kirigami.Units.gridUnit * 3 + Kirigami.Units.largeSpacing

        implicitHeight: cellHeight

        keyNavigationEnabled: true
        reuseItems: true
        focus: true
        snapMode: ListView.SnapOneItem
        cacheBuffer: width * 2
        spacing: 0
        orientation: ListView.Horizontal

        highlightMoveVelocity: -1
        highlightMoveDuration: BigscreenShell.Settings.reduceMotion ? 0 : Kirigami.Units.shortDuration

        preferredHighlightBegin: 0
        preferredHighlightEnd: cellWidth
        displayMarginBeginning: cellWidth
        displayMarginEnd: cellWidth

        function contentXAnimation(){
            const maxContentX = Math.max(0, contentWidth - width);
            const firstItem = itemAtIndex(0);
            const firstItemX = firstItem ? firstItem.x : originX;
            xAnim.to = Math.max(0, Math.min((currentIndex - 1) * cellWidth, maxContentX)) + firstItemX;
            if (xAnim.to != contentX) xAnim.restart();
        }

        onCurrentIndexChanged: contentXAnimation()

        NumberAnimation on contentX {
            id: xAnim
            easing.type: Easing.OutCubic
            duration: BigscreenShell.Settings.reduceMotion ? 0 : Kirigami.Units.shortDuration
            // When the x property of the item at index 0 changes during the animation, the animation must be re-run
            onFinished: view.contentXAnimation()
        }

        onMovementEnded: flickEnded()

        onFlickEnded: currentIndex = indexAt(mapToItem(contentItem, cellWidth, 0).x, 0)

        Keys.onLeftPressed: (event) => {
            if (currentIndex > 0) {
                Bigscreen.NavigationSoundEffects.playMovingSound();
                Bigscreen.NavigationRumble.playNavigationRumble();
                currentIndex = Math.max(0, currentIndex - 1);
                event.accepted = true;
            } else {
                event.accepted = false;
            }
        }

        Keys.onRightPressed: (event) => {
            if (currentIndex < count - 1) {
                Bigscreen.NavigationSoundEffects.playMovingSound();
                Bigscreen.NavigationRumble.playNavigationRumble();
                currentIndex = Math.min(count - 1, currentIndex + 1);
                event.accepted = true;
            } else {
                event.accepted = false;
            }
        }

        Keys.onDownPressed: {
            if (!root.navigationDown) return;
            Bigscreen.NavigationSoundEffects.playMovingSound();
            Bigscreen.NavigationRumble.playNavigationRumble();
            root.navigationDown.forceActiveFocus();
        }

        Keys.onUpPressed: {
            if (!root.navigationUp) return;
            Bigscreen.NavigationSoundEffects.playMovingSound();
            Bigscreen.NavigationRumble.playNavigationRumble();
            root.navigationUp.forceActiveFocus();
        }

        // Mouse wheel over a horizontal rail steps through cards; at either
        // end a vertical wheel continues to the previous/next home row.
        WheelHandler {
            id: rowWheelHandler

            onWheel: function(event) {
                const shift = (event.modifiers & Qt.ShiftModifier) !== 0;
                const ax = event.angleDelta.x;
                const ay = event.angleDelta.y;
                const px = event.pixelDelta.x;
                const py = event.pixelDelta.y;

                let units = 0;
                let horizontalWheel = false;
                let verticalIntent = false;

                if (ax !== 0 || ay !== 0) {
                    if (shift) {
                        units = -ay / 120 * 2;
                        horizontalWheel = true;
                    } else if (Math.abs(ax) > Math.abs(ay)) {
                        units = -ax / 120 * 2;
                        horizontalWheel = true;
                    } else {
                        units = -ay / 120 * 2;
                        verticalIntent = true;
                    }
                } else if (px !== 0 || py !== 0) {
                    if (shift || Math.abs(px) > Math.abs(py)) {
                        units = -px / 120 * 2;
                        horizontalWheel = true;
                    } else {
                        units = -py / 120 * 2;
                        verticalIntent = true;
                    }
                }

                if (units === 0) {
                    event.accepted = true;
                    return;
                }

                if (!root.activeFocus) {
                    root.forceActiveFocus();
                }

                view.wheelAccumulator += units;
                while (Math.abs(view.wheelAccumulator) >= 1.0) {
                    const step = view.wheelAccumulator > 0 ? 1 : -1;
                    const targetIndex = view.currentIndex + step;
                    if (targetIndex >= 0 && targetIndex < view.count) {
                        view.wheelAccumulator -= step;
                        view.currentIndex = targetIndex;
                    } else {
                        view.wheelAccumulator = 0;
                        if (verticalIntent && !horizontalWheel) {
                            root.moveVertical(step);
                        }
                        break;
                    }
                }
                event.accepted = true;
            }
        }
    }
}
