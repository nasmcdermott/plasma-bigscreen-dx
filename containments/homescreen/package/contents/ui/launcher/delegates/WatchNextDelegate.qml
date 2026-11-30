/*
    SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
    SPDX-License-Identifier: GPL-2.0-or-later
*/

// A card in the "Watch Next" row: one media recommendation card from a
// producer's feed (the Watch-Next Feed spec's drop directory / HTTP feeds).
// Selection replays the card's deepLink URI; the platform's scheme handlers
// resolve it (the consumer does no link resolution itself, per the spec).

import QtQuick
import QtQuick.Controls as QQC2
import org.kde.kirigami as Kirigami
import org.kde.bigscreen as Bigscreen
import org.kde.plasma.plasmoid

import "."

IconDelegate {
    id: delegate

    property var modelData: typeof model !== "undefined" ? model : null

    // Prefer the portrait poster (2:3); fall back to the landscape thumb.
    artwork: modelData ? ((modelData.poster ?? "") || (modelData.thumb ?? "")) : ""
    text: modelData ? (modelData.title ?? "") : ""
    subtitle: modelData ? ((modelData.subtitle ?? "") || (modelData.providerName ?? "") || (modelData.provider ?? "")) : ""
    useIconColors: false

    // Kind badge (continue | next | new | watchlist); unknown kinds show raw
    readonly property string kind: modelData ? (modelData.kind ?? "") : ""
    readonly property real progress: modelData ? (modelData.progress ?? 0) : 0

    // A placeholder icon while the artwork loads (or when there is none)
    iconImage: delegate.kind === "watchlist" ? "favorite" : "media-playback-start"

    onClicked: {
        Bigscreen.NavigationSoundEffects.playClickedSound();
        Bigscreen.NavigationRumble.playConfirmRumble();
        if (delegate.modelIndex >= 0) {
            Plasmoid.watchNextModel.openDeepLink(delegate.modelIndex);
        }
    }

    cardOverlay: Component {
        Item {
            // Kind badge, top-left of the artwork
            Rectangle {
                id: kindBadge
                visible: delegate.kind.length > 0
                anchors {
                    top: parent.top
                    left: parent.left
                    margins: Kirigami.Units.smallSpacing
                }
                width: kindLabel.implicitWidth + Kirigami.Units.smallSpacing * 2
                height: kindLabel.implicitHeight + Kirigami.Units.smallSpacing
                radius: height / 2
                color: Qt.rgba(0, 0, 0, 0.6)

                QQC2.Label {
                    id: kindLabel
                    anchors.centerIn: parent
                    text: {
                        switch (delegate.kind) {
                        case "continue": return i18n("Continue");
                        case "next": return i18n("Up Next");
                        case "new": return i18n("New");
                        case "watchlist": return i18n("Watchlist");
                        default: return delegate.kind;
                        }
                    }
                    font.pixelSize: 12
                    font.capitalization: Font.Capitalize
                    color: "white"
                }
            }

            // Resume progress bar along the bottom of the artwork
            Rectangle {
                id: progressTrack
                visible: delegate.progress > 0
                anchors {
                    left: parent.left
                    right: parent.right
                    bottom: parent.bottom
                }
                height: Kirigami.Units.smallSpacing * 1.5
                color: Qt.rgba(0, 0, 0, 0.5)

                Rectangle {
                    width: parent.width * delegate.progress
                    height: parent.height
                    color: Kirigami.Theme.highlightColor
                }
            }
        }
    }
}
