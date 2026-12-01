// SPDX-FileCopyrightText: 2026 Bigscreen DX Agent <agent@plasma-bigscreen-dx.local>
// SPDX-License-Identifier: GPL-2.0-or-later

// Nuvio-style immersive hero band behind the home rows.
//
// Media focus: shows the focused card's landscape art (background → thumb →
// poster) with its title/subtitle. App focus: resolves hero art from
// SteamGridDB (free API; needs a user-supplied key) and falls back to the
// app's icon. A gradient scrim keeps the rows readable and the fade keeps
// focus moves smooth.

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
    implicitHeight: Kirigami.Units.gridUnit * 9

    opacity: enabled_ ? 1 : 0
    Behavior on opacity { NumberAnimation { duration: Kirigami.Units.longDuration } }

    clip: true

    // --- Artwork ---------------------------------------------------------
    readonly property string mediaArt: {
        if (!heroData) return "";
        if (heroData.type === "media") {
            return heroData.art || "";
        }
        // App: SGDB hero, else the app icon as a last resort
        if (heroData.type === "app") {
            const cached = appHeroCache[heroData.title];
            if (cached) return cached;
            if (sgdbApiKey !== "") resolveAppHero(heroData.title, heroData.icon);
            return heroData.icon || "";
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

    // Scrim: darken toward the bottom so title and rows stay readable
    LinearGradient {
        anchors.fill: parent
        start: Qt.point(0, 0)
        end: Qt.point(0, root.height)
        gradient: Gradient {
            GradientStop { position: 0.0; color: Qt.rgba(0, 0, 0, 0.55) }
            GradientStop { position: 0.55; color: Qt.rgba(0, 0, 0, 0.25) }
            GradientStop { position: 1.0; color: Qt.rgba(0, 0, 0, 0.75) }
        }
    }

    // --- Title / subtitle -------------------------------------------------
    ColumnLayout {
        anchors {
            left: parent.left
            bottom: parent.bottom
            margins: Kirigami.Units.gridUnit
        }
        width: parent.width - Kirigami.Units.gridUnit * 2
        spacing: 0

        Kirigami.Heading {
            level: 1
            font.pixelSize: 34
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
        xhr.open("GET", "https://www.steamgriddb.com/api/v2/heroes/steam/" + gameId);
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
