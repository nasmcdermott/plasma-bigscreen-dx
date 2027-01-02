// SPDX-FileCopyrightText: 2026 Bigscreen DX contributors
// SPDX-License-Identifier: GPL-2.0-or-later

import QtQuick
import QtQuick.Layouts

import org.kde.plasma.plasmoid
import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen

AbstractIndicator {
    id: discoverIcon
    monochromeIcon: true
    icon.name: Qt.resolvedUrl("../../icons/bigscreen-discover-symbolic.svg")
    text: i18n("Bigscreen Discover")

    readonly property string storageId: "org.kde.plasma.bigscreen.softwarecenter.desktop"

    onClicked: {
        if (Plasmoid.applicationListModel.isApplicationRunning(storageId)) {
            Plasmoid.applicationListModel.maximizeApplication(storageId);
        } else {
            Plasmoid.applicationListModel.runApplication(storageId);
        }
    }
}
