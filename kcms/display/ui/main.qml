/*
    SPDX-FileCopyrightText: 2020 Aditya Mehra <aix.m@outlook.com>
    SPDX-FileCopyrightText: 2025 Devin Lin <devin@kde.org>

    SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL

*/

import QtQuick
import QtQuick.Window
import QtQuick.Layouts
import QtQuick.Controls as QQC2

import org.kde.kirigami as Kirigami
import org.kde.kcmutils as KCM
import org.kde.bigscreen as Bigscreen
import org.kde.kitemmodels as KItemModels

Bigscreen.ScrollablePage {
    id: root

    title: i18n("Display Configuration")

    background: null
    leftPadding: Kirigami.Units.smallSpacing
    topPadding: Kirigami.Units.smallSpacing
    rightPadding: Kirigami.Units.smallSpacing
    bottomPadding: Kirigami.Units.smallSpacing

    onActiveFocusChanged: {
        if (activeFocus) {
            selectedDisplayDelegate.forceActiveFocus();
        }
    }

    contentItem: ColumnLayout {
        spacing: 0
        KeyNavigation.left: root.KeyNavigation.left

        Bigscreen.ComboBoxDelegate {
            id: selectedDisplayDelegate
            text: i18n("Selected display")
            icon.name: 'preferences-desktop-display-randr-symbolic'

            model: kcm.displayModel
            textRole: 'outputName'
            valueRole: 'id'

            function updateIndex() {
                if (kcm.displayModel.selectedDisplayId != -1) {
                    selectedDisplayDelegate.currentIndex = selectedDisplayDelegate.indexOfValue(kcm.displayModel.selectedDisplayId);
                }
            }

            // Update the combobox value when the model updates or display changes
            onCountChanged: updateIndex()
            Component.onCompleted: updateIndex()
            Connections {
                target: kcm.displayModel
                function onSelectedDisplayChanged() {
                    selectedDisplayDelegate.updateIndex();
                }
            }

            onActivated: {
                kcm.displayModel.selectedDisplayId = currentValue;
                updateIndex();
            }

            KeyNavigation.down: enabledDelegate.visible ? enabledDelegate : modeDelegate
        }

        QQC2.Label {
            text: i18n("Display %1", kcm.displayModel.selectedDisplayName)
            font.pixelSize: Bigscreen.Units.headingFontPixelSize
            Layout.topMargin: Kirigami.Units.gridUnit
            Layout.bottomMargin: Kirigami.Units.gridUnit
        }

        Bigscreen.SwitchDelegate {
            id: enabledDelegate
            text: i18n("Enabled")
            visible: selectedDisplayDelegate.count > 1 // Only show if we have more than one screen
            checked: kcm.displayModel.selectedDisplayEnabled

            onClicked: {
                kcm.displayModel.selectedDisplayEnabled = checked;
                kcm.displayModel.syncDisplayOptions();
                checked = Qt.binding(() => kcm.displayModel.selectedDisplayEnabled);
            }

            KeyNavigation.down: modeDelegate
        }

        Bigscreen.ComboBoxDelegate {
            id: modeDelegate
            text: i18n("Screen mode (Resolution & Refresh Rate)")
            model: kcm.displayModel.selectedDisplayAvailableModes
            enabled: kcm.displayModel.selectedDisplayEnabled && model.length > 1

            function updateIndex() {
                currentIndex = indexOfValue(kcm.displayModel.selectedDisplayMode);
            }

            // Update the combobox value when the model updates or display changes
            onCountChanged: updateIndex()
            onModelChanged: updateIndex()
            Component.onCompleted: updateIndex()
            Connections {
                target: kcm.displayModel
                function onSelectedDisplayModeChanged() {
                    modeDelegate.updateIndex();
                }
            }

            onActivated: {
                const oldMode = kcm.displayModel.selectedDisplayMode;
                if (currentValue === oldMode) {
                    return;
                }
                kcm.displayModel.selectedDisplayMode = currentValue;
                kcm.displayModel.syncDisplayOptions();
                updateIndex();

                confirmDialog.confirm(modeDelegate, () => {
                    kcm.displayModel.selectedDisplayMode = oldMode;
                    kcm.displayModel.syncDisplayOptions();
                    modeDelegate.updateIndex();
                });
            }

            KeyNavigation.down: rotationDelegate
        }

        Bigscreen.ComboBoxDelegate {
            id: rotationDelegate
            text: i18n("Orientation")
            icon.name: "transform-rotate"
            model: kcm.displayModel.selectedDisplayRotationOptions
            enabled: kcm.displayModel.selectedDisplayEnabled
            currentIndex: kcm.displayModel.selectedDisplayRotation

            onActivated: {
                const oldRotation = kcm.displayModel.selectedDisplayRotation;
                if (currentIndex === oldRotation) {
                    return;
                }
                kcm.displayModel.selectedDisplayRotation = currentIndex;
                kcm.displayModel.syncDisplayOptions();

                confirmDialog.confirm(rotationDelegate, () => {
                    kcm.displayModel.selectedDisplayRotation = oldRotation;
                    kcm.displayModel.syncDisplayOptions();
                    rotationDelegate.currentIndex = oldRotation;
                });
            }

            Connections {
                target: kcm.displayModel
                function onSelectedDisplayRotationChanged() {
                    rotationDelegate.currentIndex = kcm.displayModel.selectedDisplayRotation;
                }
            }

            KeyNavigation.down: hdrDelegate.visible ? hdrDelegate : scaleDelegate
        }

        Bigscreen.SwitchDelegate {
            id: hdrDelegate
            text: i18n("HDR")
            description: i18n("High Dynamic Range")
            visible: kcm.displayModel.selectedDisplayHdrSupported
            enabled: kcm.displayModel.selectedDisplayEnabled
            checked: kcm.displayModel.selectedDisplayHdrEnabled

            onClicked: {
                kcm.displayModel.selectedDisplayHdrEnabled = checked;
                kcm.displayModel.syncDisplayOptions();
                checked = Qt.binding(() => kcm.displayModel.selectedDisplayHdrEnabled);
            }

            KeyNavigation.down: scaleDelegate
        }

        Bigscreen.ButtonDelegate {
            id: scaleDelegate
            text: i18n("Scale")
            description: i18nc("Scale percentage", "%1%", Math.round(kcm.displayModel.selectedDisplayScale * 100))
            enabled: kcm.displayModel.selectedDisplayEnabled

            onClicked: {
                scaleDialog.displayScale = kcm.displayModel.selectedDisplayScale;
                scaleDialog.open();
            }

            ScaleDialog {
                id: scaleDialog

                property real oldScale
                property bool pendingConfirm: false

                onOpened: {
                    oldScale = kcm.displayModel.selectedDisplayScale;
                    pendingConfirm = false;
                }

                onAccepted: {
                    if (Math.abs(scaleDialog.displayScale - oldScale) < 0.001) { // if scale hasn't changed
                        return;
                    }
                    kcm.displayModel.selectedDisplayScale = scaleDialog.displayScale;
                    kcm.displayModel.syncDisplayOptions();
                    pendingConfirm = true;
                }

                // Open the confirmation once this dialog is fully closed, so it doesn't steal focus from it
                onClosed: {
                    if (!pendingConfirm) {
                        scaleDelegate.forceActiveFocus();
                        return;
                    }
                    pendingConfirm = false;

                    const revertScale = oldScale;
                    confirmDialog.confirm(scaleDelegate, () => {
                        kcm.displayModel.selectedDisplayScale = revertScale;
                        kcm.displayModel.syncDisplayOptions();
                    });
                }
            }

            KeyNavigation.down: nightLightDelegate
        }

        QQC2.Label {
            text: i18n("Night Light")
            font.pixelSize: Bigscreen.Units.headingFontPixelSize
            Layout.topMargin: Kirigami.Units.gridUnit
            Layout.bottomMargin: Kirigami.Units.smallSpacing
        }

        Bigscreen.SwitchDelegate {
            id: nightLightDelegate
            text: i18n("Enable Night Light")
            description: i18n("Warm the screen color temperature to reduce blue light")
            icon.name: "redshift-status-on"
            checked: kcm.displayModel.nightLightEnabled

            onClicked: {
                kcm.displayModel.nightLightEnabled = checked;
                checked = Qt.binding(() => kcm.displayModel.nightLightEnabled);
            }

            KeyNavigation.down: nightLightTemperatureDelegate
        }

        Bigscreen.ButtonDelegate {
            id: nightLightTemperatureDelegate
            text: i18n("Night Light warmth")
            description: i18nc("Color temperature in kelvin", "%1 K", kcm.displayModel.nightLightTemperature)
            icon.name: "color-management"
            enabled: kcm.displayModel.nightLightEnabled

            onClicked: {
                nightLightDialog.open();
            }

            KeyNavigation.down: nightLightDelegate

            Bigscreen.Dialog {
                id: nightLightDialog
                title: i18n("Night Light warmth")
                standardButtons: Bigscreen.Dialog.Ok | Bigscreen.Dialog.Cancel
                openFocusItem: contentItem

                contentItem: Bigscreen.ButtonDelegate {
                    Keys.onLeftPressed: nightLightSlider.decrease()
                    Keys.onRightPressed: nightLightSlider.increase()
                    KeyNavigation.down: nightLightDialog.footer

                    contentItem: RowLayout {
                        spacing: Kirigami.Units.smallSpacing

                        QQC2.Slider {
                            id: nightLightSlider
                            Layout.fillWidth: true
                            from: 1700
                            to: 6500
                            stepSize: 100
                            value: kcm.displayModel.nightLightTemperature
                            snapMode: QQC2.Slider.SnapAlways
                        }

                        QQC2.Label {
                            text: i18nc("Color temperature in kelvin", "%1 K", Math.round(nightLightSlider.value))
                            font.pixelSize: Bigscreen.Units.defaultFontPixelSize
                        }
                    }
                }

                onAccepted: {
                    kcm.displayModel.nightLightTemperature = Math.round(nightLightSlider.value);
                }
                onClosed: nightLightTemperatureDelegate.forceActiveFocus()
            }
        }

        Item { Layout.fillHeight: true }

        // Must be inside contentItem, page-level children have no window and can't open
        ConfirmDialog {
            id: confirmDialog
        }
    }
}
