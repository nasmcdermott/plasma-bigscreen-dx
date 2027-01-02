// SPDX-FileCopyrightText: 2025 Devin Lin <devin@kde.org>
// SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL


import QtQuick
import QtQuick.Templates as T
import QtQuick.Layouts
import QtQuick.Controls as QQC2

import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen

T.ItemDelegate {
    id: root

    /*!
       \brief Whether the delegate should be visually raised over the view.

       \default true
     */
    property bool raisedBackground: true

    verticalPadding: Units.verticalPadding
    horizontalPadding: Units.horizontalPadding
    leftPadding: horizontalPadding
    rightPadding: horizontalPadding
    topPadding: verticalPadding
    bottomPadding: verticalPadding

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset,
                            implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset,
                             implicitContentHeight + topPadding + bottomPadding,
                             implicitIndicatorHeight + topPadding + bottomPadding)

    spacing: Kirigami.Units.smallSpacing

    topInset: TableView.view ? 0 : Math.ceil(Kirigami.Units.mediumSpacing / 2)
    bottomInset: TableView.view ? 0 : Math.ceil(Kirigami.Units.mediumSpacing / 2)
    leftInset: TableView.view ? 0 : Kirigami.Units.smallSpacing
    rightInset: TableView.view ? 0 : Kirigami.Units.smallSpacing

    focusPolicy: Qt.StrongFocus
    hoverEnabled: true
    background: DelegateBackground {
        id: delegateBackground
        control: root
        raisedBackground: root.raisedBackground
        alternateBackgroundColor: true
    }

    readonly property bool focusBackgroundActive: delegateBackground.hasAccentBackground
    readonly property bool focusBrightAccent: delegateBackground.brightAccent && delegateBackground.hasAccentBackground
    readonly property color focusContentColor: delegateBackground.contentColor
    readonly property color focusSecondaryContentColor: delegateBackground.secondaryContentColor

    // Whether a theme icon should be masked to the inverted focus color on a
    // bright accent. Full-colour artwork delegates can opt out.
    property bool maskIconOnFocus: true

    icon {
        width: Kirigami.Units.iconSizes.medium
        height: Kirigami.Units.iconSizes.medium
    }

    Layout.fillWidth: true

    onActiveFocusChanged: {
        if (activeFocus) {
            Bigscreen.NavigationSoundEffects.playMovingSound();
            Bigscreen.NavigationRumble.playNavigationRumble();            
        }
    }
}
