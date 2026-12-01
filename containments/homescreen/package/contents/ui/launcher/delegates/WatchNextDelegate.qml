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

    // Fire-TV-home-style row: cards are 16:9 landscape stills, so prefer the
    // landscape artwork slots; the portrait poster is only a last resort and
    // gets cropped to the card (PreserveAspectCrop) when it is all a producer
    // sent (spec §3: poster 2:3, thumb/background 16:9).
    artwork: modelData ? ((modelData.thumb ?? "") || (modelData.background ?? "") || (modelData.poster ?? "")) : ""
    text: modelData ? (modelData.title ?? "") : ""
    // Producer-provided subtitle only ("S# E# · epTitle" or "Genre · Genre · Year").
    // No provider/source fallback: source labels are not descriptions (user request).
    subtitle: modelData ? (modelData.subtitle ?? "") : ""
    useIconColors: false

    // Kind badge (continue | next | new | watchlist); unknown kinds show raw
    readonly property string kind: modelData ? (modelData.kind ?? "") : ""
    readonly property real progress: modelData ? (modelData.progress ?? 0) : 0

    // Source badge: which app the content is sourced from. The model role is
    // the provider's display name (spec §3 provider.name, §1.3 TXT name=).
    // Icons resolve from the provider's desktop entry; the map below covers
    // known producers. Unknown names show a neutral source glyph so the
    // origin is still visible (waydroid-sourced cards will carry the Android
    // app's icon once the bridge publishes provider.icon; see
    // docs/waydroid-leanback-bridge.md).
    readonly property string providerName: modelData ? (modelData.providerName ?? "") : ""
    // Provider display name → badge artwork. Known producers resolve to a
    // local icon file (Image is used instead of Kirigami.Icon: live-tested,
    // the theme-icon item rendered these sources unreliably inside the card
    // overlay). Unknown producers resolve to "" and the badge shows a
    // neutral source glyph. Once the spec gains provider.icon (an https URL
    // or icon name), a producer-published icon goes through the same slot.
    function providerIconSource(name) {
        const n = (name ?? "").toLowerCase();
        if (n.indexOf("nuvio") >= 0)
            return "/usr/share/icons/hicolor/512x512/apps/com.nuvio.media.desktop.png";
        return "";
    }

    // A placeholder icon while the artwork loads (or when there is none)
    iconImage: delegate.kind === "watchlist" ? "favorite" : "media-playback-start"

    onClicked: {
        Bigscreen.NavigationSoundEffects.playClickedSound();
        Bigscreen.NavigationRumble.playConfirmRumble();
        // The row's model may be a kind-filter proxy (Watch Next vs "Next up
        // for you" rows), so address the card by its stable id rather than a
        // view row index.
        const cardId = delegate.modelData ? (delegate.modelData.cardId ?? "") : "";
        if (cardId.length > 0) {
            Plasmoid.watchNextModel.openDeepLinkForCardId(cardId);
        }
    }

    cardOverlay: Component {
        Item {
            // Kind badge, top-left of the artwork. "continue" cards are not
            // badged: the progress bar and the row's title already say it
            // (matches the Fire TV reference row, where continuing items are
            // unbadged and other card kinds stand out).
            Rectangle {
                id: kindBadge
                visible: delegate.kind.length > 0 && delegate.kind !== "continue"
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

            // Resume progress bar along the bottom of the artwork: a thin
            // full-width bar like the Fire TV / Netflix continue-watching rows
            Rectangle {
                id: progressTrack
                visible: delegate.progress > 0
                anchors {
                    left: parent.left
                    right: parent.right
                    bottom: parent.bottom
                }
                height: 4
                color: Qt.rgba(0, 0, 0, 0.5)

                Rectangle {
                    width: parent.width * delegate.progress
                    height: parent.height
                    color: "white"
                }
            }

            // Source badge, bottom-right of the artwork: the provider's app
            // icon in the same translucent pill language as the kind badge,
            // nudged above the progress bar on continue cards.
            Rectangle {
                id: sourceBadge
                visible: delegate.providerName.length > 0
                anchors {
                    right: parent.right
                    bottom: parent.bottom
                    margins: Kirigami.Units.smallSpacing + (delegate.progress > 0 ? progressTrack.height : 0)
                }
                width: Kirigami.Units.gridUnit * 1.5
                height: width
                radius: height / 2
                color: Qt.rgba(0, 0, 0, 0.6)

                Image {
                    visible: delegate.providerIconSource(delegate.providerName) !== ""
                    anchors.fill: parent
                    anchors.margins: Kirigami.Units.smallSpacing * 0.75
                    fillMode: Image.PreserveAspectFit
                    source: delegate.providerIconSource(delegate.providerName)
                }
                Kirigami.Icon {
                    visible: delegate.providerIconSource(delegate.providerName) === ""
                    anchors.fill: parent
                    anchors.margins: Kirigami.Units.smallSpacing * 0.75
                    source: "video-display"
                }
            }
        }
    }
}
