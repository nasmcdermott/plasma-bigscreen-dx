/*
    SPDX-FileCopyrightText: 2019 Marco Martin <mart@kde.org>
    SPDX-FileCopyrightText: 2013-2017 Jan Grulich <jgrulich@redhat.com>

    SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

import QtQuick
import QtQuick.Layouts
import org.kde.plasma.core as PlasmaCore
import org.kde.plasma.components as PlasmaComponents
import org.kde.kirigami as Kirigami
import org.kde.plasma.plasmoid
import org.kde.bigscreen as Bigscreen

AbstractIndicator {
    id: connectionIcon
    text: i18n("Internet Settings")

    // Async replacement for PlasmaNM.ConnectionIcon: NetworkManagerQt builds
    // devices/access points with blocking D-Bus calls on the GUI thread and
    // can deadlock shell startup when Wi-Fi is enabled.
    Bigscreen.NetworkStatus {
        id: networkStatus
    }

    icon.name: networkStatus.connectionIcon

    PlasmaComponents.BusyIndicator {
        id: connectingIndicator

        anchors.fill: parent
        running: networkStatus.connecting
        visible: running
    }

    onClicked: {
        Plasmoid.openSettings("kcm_mediacenter_wifi")
    }
}
