// SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as QQC2

import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen

Bigscreen.SidebarOverlay {
    id: root

    openFocusItem: launcherView

    function scrollLaunchers(angleY, pixelY) {
        // Three entries per physical wheel notch (120 units) so long lists
        // stay quick, and a sensible height in pixels for touchpads/high-res
        // wheels (120 px = one notch equivalent).
        let units = 0;
        if (angleY !== 0) {
            units = -angleY / 120 * 3;
        } else if (pixelY !== 0) {
            units = -pixelY / 40;
        }
        if (units === 0) {
            return;
        }
        launcherView.wheelAccumulator += units;
        while (Math.abs(launcherView.wheelAccumulator) >= 1.0) {
            const step = launcherView.wheelAccumulator > 0 ? 1 : -1;
            launcherView.wheelAccumulator -= step;
            const target = Math.max(0, Math.min(launcherView.count - 1, launcherView.currentIndex + step));
            if (target < 0 || target >= launcherView.count) {
                launcherView.wheelAccumulator = 0;
                break;
            }
            launcherView.currentIndex = target;
            launcherView.positionViewAtIndex(target, ListView.Contain);
        }
        if (!launcherView.activeFocus) {
            launcherView.forceActiveFocus();
        }
    }

    Connections {
        target: root
        function onOpened() {
            launcherView.currentIndex = kcm.launchpadOptionModel.findByStorageId(kcm.searchLauncherApp);
            Qt.callLater(function() {
                launcherView.forceActiveFocus();
            });
        }
    }

    header: Bigscreen.SidebarOverlayHeader {
        iconSource: "search"
        title: i18n("Search launcher")
    }

    content: ColumnLayout {
        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

            ListView {
                id: launcherView
                property bool customWheelScroll: true
                property real wheelAccumulator: 0
                anchors.fill: parent
                clip: true
                spacing: Kirigami.Units.smallSpacing
                model: kcm.launchpadOptionModel
                focus: true
                keyNavigationEnabled: true
                highlightMoveDuration: 0

                Keys.onLeftPressed: root.close()

                WheelHandler {
                    blocking: true
                    onWheel: function(event) {
                        root.scrollLaunchers(event.angleDelta.y, event.pixelDelta.y);
                        event.accepted = true;
                    }
                }

                delegate: Bigscreen.ButtonDelegate {
                    id: launcherDelegate
                    width: ListView.view.width - ListView.view.leftMargin - ListView.view.rightMargin

                    icon.name: model.icon || "search"
                    text: model.name
                    description: model.storageId.length > 0 ? (model.description || model.storageId) : i18n("Built-in Bigscreen search")

                    trailing: Kirigami.Icon {
                        implicitWidth: Kirigami.Units.iconSizes.smallMedium
                        implicitHeight: implicitWidth
                        source: "dialog-positive"
                        color: launcherDelegate.focusBackgroundActive ? launcherDelegate.focusContentColor : Kirigami.Theme.textColor
                        isMask: launcherDelegate.focusBrightAccent && Bigscreen.IconUtils.isMonochrome("dialog-positive")
                        visible: kcm.searchLauncherApp === model.storageId
                    }

                    onClicked: {
                        kcm.setSearchLauncherApp(model.storageId);
                        root.close();
                    }
                }
            }
        }
    }
}
