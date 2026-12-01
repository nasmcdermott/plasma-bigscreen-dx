// SPDX-FileCopyrightText: 2026 Bigscreen DX Agent <agent@plasma-bigscreen-dx.local>
// SPDX-License-Identifier: GPL-2.0-or-later

// Nuvio-style immersive hero: a full-screen backdrop behind the whole
// home (header, clock and rows on top).
//
// Media focus: shows the focused card's landscape art (background → thumb →
// poster) with its title/subtitle. App focus: resolves hero art from
// SteamGridDB (free API; needs a user-supplied key); without a key the
// wallpaper shows through and only the title overlay is drawn. A gradient
// scrim keeps the clock, title and rows readable.

import QtQuick
import QtQuick.Layouts
import Qt5Compat.GraphicalEffects

import org.kde.plasma.plasmoid
import org.kde.kirigami as Kirigami

Item {
    id: root

    // From LauncherHome: what is currently focused.
    property var heroData: null
    property bool showHero: Plasmoid.configuration.showHero

    readonly property bool enabled_: showHero && heroData !== null && height > 0

    // SteamGridDB (https://www.steamgriddb.com) — key set in the home settings
    readonly property string sgdbApiKey: Plasmoid.configuration.steamGridDbApiKey

    // Resolved hero url for app items ("title" → SGDB → url). In-memory cache:
    // resolution is one autocomplete + one heroes call per distinct app name.
    property var appHeroCache: ({})
    property string resolvedAppHeroUrl: ""
    property string resolvingFor: ""

    width: parent ? parent.width : 0
    implicitHeight: parent ? parent.height : 0

    opacity: enabled_ ? 1 : 0
    Behavior on opacity { NumberAnimation { duration: Kirigami.Units.longDuration } }

    clip: true

    // --- Artwork ---------------------------------------------------------
    readonly property string mediaArt: {
        if (!heroData) return "";
        if (heroData.type === "media") {
            return heroData.art || "";
        }
        // App: SGDB hero; without a key (or a miss) the wallpaper shows
        // through — a stretched app icon over a full screen looks bad.
        if (heroData.type === "app") {
            const cached = appHeroCache[heroData.title];
            if (cached) return cached;
            if (sgdbApiKey !== "") resolveAppHero(heroData.title, heroData.icon);
            return "";
        }
        return "";
    }

    Image {
        id: artImage
        anchors.fill: parent
        source: root.mediaArt
        fillMode: Image.PreserveAspectCrop
        asynchronous: true
        opacity: status === Image.Ready ? 1 : 0
        Behavior on opacity { NumberAnimation { duration: Kirigami.Units.longDuration } }
    }

    // Scrim: darken the top (clock/title legibility) and the bottom (rows)
    LinearGradient {
        anchors.fill: parent
        start: Qt.point(0, 0)
        end: Qt.point(0, root.height)
        gradient: Gradient {
            GradientStop { position: 0.0; color: Qt.rgba(0, 0, 0, 0.45) }
            GradientStop { position: 0.35; color: Qt.rgba(0, 0, 0, 0.15) }
            GradientStop { position: 1.0; color: Qt.rgba(0, 0, 0, 0.65) }
        }
    }

    // --- Title / subtitle: upper-left, under the clock --------------------
    property real titleTopMargin: 0

    ColumnLayout {
        anchors {
            left: parent.left
            top: parent.top
            leftMargin: Kirigami.Units.gridUnit * 4
            topMargin: root.titleTopMargin
            rightMargin: Kirigami.Units.gridUnit * 4
        }
        width: parent.width - Kirigami.Units.gridUnit * 8
        spacing: 0

        Kirigami.Heading {
            level: 1
            font.pixelSize: 40
            font.weight: Font.DemiBold
            color: "white"
            elide: Text.ElideRight
            Layout.fillWidth: true
            text: heroData ? (heroData.title || "") : ""
        }

        Kirigami.Heading {
            level: 4
            color: Qt.rgba(1, 1, 1, 0.8)
            elide: Text.ElideRight
            Layout.fillWidth: true
            visible: text !== ""
            text: heroData ? (heroData.subtitle || "") : ""
        }
    }

    // --- SteamGridDB resolution ------------------------------------------
    function resolveAppHero(title, icon) {
        if (sgdbApiKey === "" || title === "" || resolvingFor === title) {
            return;
        }
        resolvingFor = title;
        const url = "https://www.steamgriddb.com/api/v2/search/autocomplete/" +
            encodeURIComponent(title);
        const xhr = new XMLHttpRequest();
        xhr.open("GET", url);
        xhr.setRequestHeader("Authorization", "Bearer " + sgdbApiKey);
        xhr.onreadystatechange = function() {
            if (xhr.readyState !== XMLHttpRequest.DONE) return;
            try {
                const resp = JSON.parse(xhr.responseText);
                if (resp.success && resp.data && resp.data.length > 0) {
                    fetchHeroForGame(resp.data[0].id);
                    return; // fetchHeroForGame stores the cache entry
                }
            } catch (e) { /* fall through to icon fallback */ }
            resolvingFor = "";
            if (icon) appHeroCache[title] = icon;
        };
        xhr.send();
    }

    function fetchHeroForGame(gameId) {
        const xhr = new XMLHttpRequest();
        // /heroes/game/ takes the SGDB internal id that autocomplete returns
        // (unlike /heroes/steam/, which takes Steam appids)
        xhr.open("GET", "https://www.steamgriddb.com/api/v2/heroes/game/" + gameId);
        xhr.setRequestHeader("Authorization", "Bearer " + sgdbApiKey);
        xhr.onreadystatechange = function() {
            if (xhr.readyState !== XMLHttpRequest.DONE) return;
            try {
                const resp = JSON.parse(xhr.responseText);
                if (resp.success && resp.data && resp.data.length > 0) {
                    // Prefer a wide hero; the first entry is the popular one
                    appHeroCache[resolvingFor] = resp.data[0].url;
                }
            } catch (e) { /* leave unresolved → icon fallback */ }
            resolvingFor = "";
        };
        xhr.send();
    }
}
