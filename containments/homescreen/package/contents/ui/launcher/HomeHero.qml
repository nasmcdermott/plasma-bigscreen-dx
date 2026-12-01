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
            if (cached !== undefined) return cached; // "" = known miss
            if (sgdbApiKey !== "") resolveAppHero(heroData.title);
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
    // Cache maps app title → hero url, or "" for a known miss. Persisted in
    // the applet config so lookups learned once are instant from then on.
    Component.onCompleted: loadHeroMap()

    function loadHeroMap() {
        try {
            const saved = JSON.parse(Plasmoid.configuration.sgdbHeroMap || "{}");
            // Version bump: drop cached misses from older matching logic so
            // they retry with the multi-candidate search.
            const stale = saved["_v"] !== 1;
            for (const title in saved) {
                if (title === "_v") continue;
                if (stale && saved[title] === "") continue;
                appHeroCache[title] = saved[title];
            }
            if (stale) saveHeroMap();
        } catch (e) { /* corrupt map: ignore */ }
        prefetchTimer.restart();
    }

    function saveHeroMap() {
        appHeroCache["_v"] = 1;
        Plasmoid.configuration.sgdbHeroMap = JSON.stringify(appHeroCache);
    }

    // Clean an app title into a plausible game/storefront search term:
    // drop parenthesised/bracketed qualifiers and common non-game suffixes.
    function heroSearchTerm(title) {
        return title
            .replace(/[\(\[].*?[\)\]]/g, " ")
            .replace(/\b(Browser|Player|Manager|Client|Launcher|Edition|App)\b/g, " ")
            .replace(/\s+/g, " ").trim();
    }

    function resolveAppHero(title) {
        if (sgdbApiKey === "" || title === "" || resolvingFor === title
                || appHeroCache[title] !== undefined) {
            return;
        }
        resolvingFor = title;
        const url = "https://www.steamgriddb.com/api/v2/search/autocomplete/" +
            encodeURIComponent(heroSearchTerm(title));
        const xhr = new XMLHttpRequest();
        xhr.open("GET", url);
        xhr.setRequestHeader("Authorization", "Bearer " + sgdbApiKey);
        xhr.onreadystatechange = function() {
            if (xhr.readyState !== XMLHttpRequest.DONE) return;
            try {
                const resp = JSON.parse(xhr.responseText);
                if (resp.success && resp.data && resp.data.length > 0) {
                    // The first autocomplete hit often has no hero art (e.g.
                    // "Dolphin" the file manager term vs entries that do);
                    // walk the first few candidates until one has heroes.
                    const ids = resp.data.slice(0, 4).map(c => c.id);
                    fetchHeroForGame(title, ids, 0);
                    return; // fetchHeroForGame stores the cache entry
                }
            } catch (e) { /* fall through to miss */ }
            resolvingFor = "";
            appHeroCache[title] = ""; // known miss: don't refetch every focus
            saveHeroMap();
        };
        xhr.send();
    }

    function fetchHeroForGame(title, candidateIds, candidateIndex) {
        if (candidateIndex >= candidateIds.length) {
            appHeroCache[title] = "";
            saveHeroMap();
            resolvingFor = "";
            return;
        }
        const xhr = new XMLHttpRequest();
        // /heroes/game/ takes the SGDB internal id that autocomplete returns
        // (unlike /heroes/steam/, which takes Steam appids)
        xhr.open("GET", "https://www.steamgriddb.com/api/v2/heroes/game/" + candidateIds[candidateIndex]);
        xhr.setRequestHeader("Authorization", "Bearer " + sgdbApiKey);
        xhr.onreadystatechange = function() {
            if (xhr.readyState !== XMLHttpRequest.DONE) return;
            try {
                const resp = JSON.parse(xhr.responseText);
                if (resp.success && resp.data && resp.data.length > 0) {
                    // Wide hero picked for quality vs. decode cost: webp when
                    // offered, otherwise the smallest candidate ≥ Full HD.
                    let best = null;
                    for (const candidate of resp.data) {
                        if (candidate.width < 1600) continue;
                        const isWebp = (candidate.mime || "").includes("webp");
                        if (!best
                            || (isWebp && !(best.mime || "").includes("webp"))
                            || (candidate.width < best.width && isWebp === (best.mime || "").includes("webp"))) {
                            best = candidate;
                        }
                    }
                    appHeroCache[title] = best ? best.url : "";
                    saveHeroMap();
                } else {
                    // No heroes for this candidate: try the next one.
                    fetchHeroForGame(title, candidateIds, candidateIndex + 1);
                    return;
                }
            } catch (e) {
                fetchHeroForGame(title, candidateIds, candidateIndex + 1);
                return;
            }
            resolvingFor = "";
        };
        xhr.send();
    }

    // Prefetch: resolve heroes for every installed app shortly after the
    // shell starts, staggered so browsing the app rows later is instant.
    Timer {
        id: prefetchTimer
        interval: 600
        repeat: true
        property int nextIndex: 0
        onTriggered: {
            if (sgdbApiKey === "") {
                stop();
                return;
            }
            const list = Plasmoid.applicationListModel;
            const total = list.rowCount ? list.rowCount() : 0;
            if (nextIndex >= total) {
                stop();
                return;
            }
            const title = (list.itemMap(nextIndex) || {}).name || "";
            nextIndex++;
            if (title !== "" && appHeroCache[title] === undefined) {
                resolveAppHero(title);
            }
        }
    }
}
