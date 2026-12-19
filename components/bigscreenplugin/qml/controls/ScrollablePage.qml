// SPDX-FileCopyrightText: 2026 Devin Lin <devin@kde.org>
// SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL

import QtQuick
import QtQuick.Layouts
import QtQuick.Window
import QtQuick.Controls as QQC2

import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen

/**
 * Scrollable page built on Kirigami.ScrollablePage that always
 * keeps the selected item on the page in view.
 */

Kirigami.ScrollablePage {
    id: root

    // HACK: There are cases where Window.window is null until a parent is set for the page.
    //       Window.window doesn't seem to automatically listen to value changes, so we need to reload
    //       the entire Connections to get a non-null window.
    property var __window: null

    onParentChanged: {
        if (parent) {
            if (Window.window && __window !== Window.window) {
                __window = Window.window
                Window.window.activeFocusItemChanged.connect(__onActiveFocusItemChanged);
            }
        }
    }

    Component.onCompleted: {
        if (Window.window && __window !== Window.window) {
            __window = Window.window;
            Window.window.activeFocusItemChanged.connect(__onActiveFocusItemChanged);
        }
    }

    Component.onDestruction: {
        if (__window) {
            __window.activeFocusItemChanged.disconnect(__onActiveFocusItemChanged);
        }
    }

    function __onActiveFocusItemChanged() {
        // If the active focused item is a child of this page, scroll to where it is
        let item = Window.activeFocusItem;
        if (__isChildOfRoot(item)) {
            // ensureVisible requires offset since it assumes flickable's coordinate system
            const itemPosition = root.flickable.contentItem.mapFromItem(item, 0, 0);
            if (__isInsideNestedFlickable(item)) {
                // The nested view (e.g. a horizontal card rail) owns scrolling
                // along its own axis; while it animates, a child's mapped x can
                // transiently point outside the viewport, and following it
                // would drag THIS page horizontally. Keep such items in view
                // vertically only.
                __ensureVisibleVertical(item, itemPosition.y - item.y);
            } else {
                root.ensureVisible(item, itemPosition.x - item.x, itemPosition.y - item.y);
            }
        }
    }

    // Vertical-only variant of ensureVisible, for items inside nested views.
    function __ensureVisibleVertical(item, yOffset) {
        const actualItemY = item.y + yOffset
        const viewYPosition = (item.height <= root.flickable.height)
            ? Math.round(actualItemY + item.height / 2 - root.flickable.height / 2)
            : actualItemY
        if (actualItemY < root.flickable.contentY) {
            root.flickable.contentY = Math.max(0, viewYPosition)
        } else if ((actualItemY + item.height) > (root.flickable.contentY + root.flickable.height)) {
            root.flickable.contentY = Math.min(root.flickable.contentHeight - root.flickable.height, viewYPosition)
        }
        root.flickable.returnToBounds()
    }

    // Whether the item sits inside a view nested below this page's own
    // flickable (ListView and GridView are Flickables too)
    function __isInsideNestedFlickable(item) {
        var cur = item.parent;
        while (cur !== null && cur !== undefined) {
            if (cur === root.flickable) {
                return false;
            }
            if (cur instanceof Flickable) {
                return true;
            }
            cur = cur.parent;
        }
        return false;
    }

    // Whether the item is a child of root
    function __isChildOfRoot(item) {
        var cur = item;
        while (cur !== null) {
            if (cur === root.flickable) {
                return true;
            }
            cur = cur.parent;
        }
        return false;
    }
}
