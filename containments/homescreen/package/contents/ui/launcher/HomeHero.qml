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
import org.kde.bigscreen.shell as BigscreenShell
import org.kde.private.biglauncher

Item {
    id: root

    // From LauncherHome: what is currently focused.
    property var heroData: null
    property bool showHero: Plasmoid.configuration.showHero
    readonly property bool heroGradientsEnabled: Plasmoid.configuration.heroGradients !== false

    readonly property bool enabled_: showHero && heroData !== null && height > 0
    readonly property real infoContentWidth: Math.min(infoColumn.width, Math.max(
        heroLogoImage.visible ? heroLogoImage.width : 0,
        titleHeading.visible ? titleHeading.contentWidth : 0,
        subtitleHeading.visible ? subtitleHeading.contentWidth : 0,
        synopsisHeading.visible ? synopsisHeading.contentWidth : 0
    ))
    readonly property var infoBounds: {
        const topLeft = infoColumn.mapToItem(root, 0, 0);
        return { x: topLeft.x, y: topLeft.y, width: infoContentWidth, height: infoColumn.height };
    }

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
        cacheVersion; // dependency: re-evaluate when the cache updates
        appArtworkRevision;
        if (!heroData) return "";
        if (heroData.type === "media") {
            return heroData.art || "";
        }
        // App: SGDB hero; without a key (or a miss) the wallpaper shows
        // through — a stretched app icon over a full screen looks bad.
        // Resolution is triggered from onHeroDataChanged (not here) to keep
        // side effects out of this binding.
        if (heroData.type === "app") {
            const o = activeOverride;
            if (o && o.hero) return o.hero;                      // user custom
            const a = appArtworkFor(heroData.storageId);
            if (a && a.background) return a.background;            // app-provided
            if (!appSgdbEnabled(heroData.storageId)) return "";    // SGDB disabled
            const cached = appHeroCache[heroData.title];
            return (cached && cached.h) || ""; // "" = known miss
        }
        return "";
    }

    // Logo (SGDB for apps; the spec's `logo` field for media when present)
    readonly property string heroLogo: {
        cacheVersion; // dependency: re-evaluate when the cache updates
        appArtworkRevision;
        if (!heroData) return "";
        if (heroData.type === "media") {
            return heroData.logo || "";
        }
        if (heroData.type === "app") {
            const o = activeOverride;
            if (o && o.logo) return o.logo;
            const a = appArtworkFor(heroData.storageId);
            if (a && a.logo) return a.logo;
            if (!appSgdbEnabled(heroData.storageId)) return "";
            const cached = appHeroCache[heroData.title];
            return (cached && cached.l) || "";
        }
        return "";
    }

    // Bumped on every cache mutation so hero bindings re-evaluate
    property int cacheVersion: 0

    // App-provided artwork comes from manifests and the runtime update API.
    // Reading revision here keeps every artwork binding reactive.
    readonly property int appArtworkRevision: AppArtwork.revision

    function appArtworkFor(storageId) {
        appArtworkRevision;
        if (!storageId) return null;
        return AppArtwork.artworkFor(storageId);
    }


    // Per-app image overrides, keyed by storageId:
    // { "<storageId>": { sgdb: bool, hero: url, logo: url, tile: url, tilePortrait: url } }
    signal overridesChanged()

    function overridesMap() {
        try {
            return JSON.parse(Plasmoid.configuration.sgdbOverrides || "{}");
        } catch (e) {
            return {};
        }
    }

    function appOverride(storageId) {
        if (!storageId) return null;
        return overridesMap()[storageId] ?? null;
    }

    function setAppOverride(storageId, title, patch) {
        const map = overridesMap();
        const current = map[storageId] || {};
        for (const key in patch) {
            current[key] = patch[key];
        }
        map[storageId] = current;
        Plasmoid.configuration.sgdbOverrides = JSON.stringify(map);
        // Drop the title's cached SGDB entry so the change takes effect now
        if (title && appHeroCache[title] !== undefined) {
            delete appHeroCache[title];
        }
        saveHeroMap();
        cacheVersion++;
        overridesChanged();
        if (patch.sgdb === true && title && appSgdbEnabled(storageId)) {
            if (appHeroCache[title] === undefined) {
                resolveAppHero(title, pendingSubtitles[title] || "", storageId);
            }
            if (appTileCache[title] === undefined && Plasmoid.configuration.showTileArt) {
                resolveAppTile(title, pendingSubtitles[title] || "", storageId);
            }
        }
    }

    // --- Tile art (SteamGridDB horizontal grids) --------------------------
    // Grid cards' background artwork: resolved per app title (same ranked
    // search as heroes), cached in sgdbTileMap. Custom per-app URLs live in
    // sgdbOverrides ({"tile": url} or {"tile": ""} to force-disable).
    readonly property bool showTileArt: Plasmoid.configuration.showTileArt
    property var appTileCache: ({})
    property string tileResolvingFor: ""

    function loadTileMap() {
        try {
            const saved = JSON.parse(Plasmoid.configuration.sgdbTileMap || "{}");
            const stale = saved["_v"] !== 2;
            for (const title in saved) {
                if (title === "_v") continue;
                if (stale) continue;
                appTileCache[title] = saved[title];
            }
            if (stale) saveTileMap();
        } catch (e) { /* corrupt map: ignore */ }
    }

    function saveTileMap() {
        appTileCache["_v"] = 2; // map format version
        Plasmoid.configuration.sgdbTileMap = JSON.stringify(appTileCache);
        cacheVersion++;
    }

    // What a particular tile should show. Order: explicit user URL >
    // app-provided art > per-app SGDB off > resolved SGDB cache. Empty
    // override strings mean "no custom URL" so they fall through to the
    // app-provided manifest instead of blanking the card. Explicit custom
    // and app-provided art are not hidden by the SGDB toggle.
    readonly property var tileArtBinding: {
        cacheVersion; // dependency
        appArtworkRevision;
        return null;
    }
    function tileArtFor(storageId, title, orientation) {
        appArtworkRevision; // dependency for direct delegate bindings
        cacheVersion; // re-evaluate after async SGDB tiles resolve or overrides change
        const portrait = orientation === "portrait";
        const o = storageId ? appOverride(storageId) : null;
        if (o) {
            const custom = portrait ? o.tilePortrait : o.tile;
            if (custom) return custom;
        }
        const a = appArtworkFor(storageId);
        if (a) {
            const provided = portrait ? a.tilePortrait : a.tileLandscape;
            if (provided) return provided;
        }
        if (!Plasmoid.configuration.showTileArt) return "";
        if (!appSgdbEnabled(storageId)) return "";
        const cached = appTileCache[title];
        return (cached && cached.t) || "";
    }

    function resolveAppTile(title, subtitle, storageId) {
        if (sgdbApiKey === "" || !Plasmoid.configuration.showTileArt
                || !title || tileResolvingFor === title
                || appTileCache[title] !== undefined
                || !appSgdbEnabled(storageId)) {
            return;
        }
        pendingSubtitles[title] = subtitle || pendingSubtitles[title] || "";
        tileResolvingFor = title;
        const phases = [];
        if (pendingSubtitles[title] !== "") {
            phases.push(heroSearchTerm(title + " " + pendingSubtitles[title]));
        }
        phases.push(heroSearchTerm(title));
        searchTilesFor(title, phases, 0);
    }

    function searchTilesFor(title, phases, phaseIndex) {
        const term = phases[phaseIndex];
        const url = "https://www.steamgriddb.com/api/v2/search/autocomplete/" +
            encodeURIComponent(term);
        const xhr = new XMLHttpRequest();
        xhr.open("GET", url);
        xhr.setRequestHeader("Authorization", "Bearer " + sgdbApiKey);
        xhr.onreadystatechange = function() {
            if (xhr.readyState !== XMLHttpRequest.DONE) return;
            let ranked = [];
            try {
                const resp = JSON.parse(xhr.responseText);
                if (resp.success && resp.data && resp.data.length > 0) {
                    ranked = rankAutocompleteCandidates(resp.data, title);
                }
            } catch (e) { /* fall through */ }
            if (ranked.length > 0) {
                fetchTileForGame(title, ranked, 0, phases, phaseIndex);
            } else {
                nextTilePhase(title, phases, phaseIndex);
            }
        };
        xhr.send();
    }

    function nextTilePhase(title, phases, phaseIndex) {
        if (phaseIndex + 1 < phases.length) {
            searchTilesFor(title, phases, phaseIndex + 1);
        } else {
            appTileCache[title] = { t: "" }; // known miss: don't refetch
            saveTileMap();
            tileResolvingFor = "";
        }
    }

    function fetchTileForGame(title, candidateIds, candidateIndex, phases, phaseIndex) {
        if (candidateIndex >= candidateIds.length) {
            if (appTileCache[title] === undefined) {
                appTileCache[title] = { t: "" }; // known miss
                saveTileMap();
            }
            nextTilePhase(title, phases, phaseIndex);
            return;
        }
        const xhr = new XMLHttpRequest();
        // One endpoint serves every grid type; orientation filtering is
        // client-side below (tested: the API ignores ?orientation=).
        xhr.open("GET", "https://www.steamgriddb.com/api/v2/grids/game/"
            + candidateIds[candidateIndex]);
        xhr.setRequestHeader("Authorization", "Bearer " + sgdbApiKey);
        xhr.onreadystatechange = function() {
            if (xhr.readyState !== XMLHttpRequest.DONE) return;
            let found = null;
            try {
                const resp = JSON.parse(xhr.responseText);
                if (resp.success && resp.data && resp.data.length > 0) {
                    // Horizontal only (width > height), official style first,
                    // then score, then resolution; skip joke/NSFW/animated.
                    let best = null;
                    for (const candidate of resp.data) {
                        if (candidate.humor || candidate.nsfw) continue;
                        if ((candidate.mime || "").includes("gif")) continue;
                        if ((candidate.width || 0) <= (candidate.height || 0)) continue; // portrait
                        const official = candidate.style === "official" ? 0 : 1;
                        const bestOfficial = best ? (best.style === "official" ? 0 : 1) : 1;
                        if (!best
                            || official < bestOfficial
                            || (official === bestOfficial
                                && ((candidate.score || 0) > (best.score || 0)
                                    || ((candidate.score || 0) === (best.score || 0)
                                        && (candidate.width || 0) > (best.width || 0))))) {
                            best = candidate;
                        }
                    }
                    found = best ? best.url : null;
                }
            } catch (e) { /* fall through */ }
            if (found !== null) {
                appTileCache[title] = { t: found };
                saveTileMap();
                tileResolvingFor = "";
            } else {
                fetchTileForGame(title, candidateIds, candidateIndex + 1, phases, phaseIndex);
            }
        };
        xhr.send();
    }

    // Re-kick the tile prefetcher when the master toggle flips on (no
    // shell restart needed).
    Connections {
        target: Plasmoid.configuration
        function onShowTileArtChanged() {
            if (Plasmoid.configuration.showTileArt && sgdbApiKey !== "" && root.prefetchDone) {
                tilePrefetchTimer.restart();
            }
        }
    }

    // Tile prefetch: after the hero prefetch finishes, walk the list once
    // more, one SGDB request per tick, for apps without a cached tile.
    Timer {
        id: tilePrefetchTimer
        interval: 350
        repeat: true
        property int nextIndex: 0
        onTriggered: {
            if (!Plasmoid.configuration.showTileArt || sgdbApiKey === "") {
                stop();
                return;
            }
            const list = Plasmoid.applicationListModel;
            const total = list.rowCount ? list.rowCount() : 0;
            if (nextIndex >= total) {
                stop();
                return;
            }
            const map = list.itemMap(nextIndex) || {};
            nextIndex++;
            const title = map.name || "";
            const appArt = appArtworkFor(map.storageId);
            if (title !== "" && appTileCache[title] === undefined
                    && !(appArt && (appArt.tileLandscape || appArt.tilePortrait))
                    && appSgdbEnabled(map.storageId)) {
                resolveAppTile(title, map.comment || "", map.storageId || "");
            }
        }
    }

    // The focused app's override (recomputed with the cache version so
    // edits made from the quick settings re-evaluate the hero bindings)
    readonly property var activeOverride: {
        cacheVersion;
        if (!heroData || heroData.type !== "app" || !heroData.storageId) return null;
        return appOverride(heroData.storageId);
    }

    onHeroDataChanged: {
        if (!heroData || heroData.type !== "app" || heroData.title === "") {
            return;
        }
        if (sgdbApiKey === "" || appHeroCache[heroData.title] !== undefined) {
            return;
        }
        // App-provided art replaces the SGDB lookup for this app.
        const appArt = appArtworkFor(heroData.storageId);
        if (appArt && (appArt.background || appArt.logo)) {
            return;
        }
        // Don't resolve from focus before the prefetch has had a chance to
        // learn the app's description — a bare-title hit can pick a wrong
        // game entry and then block the better phrase search.
        if (!prefetchDone && pendingSubtitles[heroData.title] === undefined) {
            return;
        }
        // SGDB disabled for this app (system apps by default; explicit
        // per-app overrides can turn it back on).
        if (!appSgdbEnabled(heroData.storageId)) {
            return;
        }
        resolveAppHero(heroData.title, heroData.subtitle || "", heroData.storageId || "");
    }

    // Seam prevention: the displayed art (currentArtUrl) only changes when a
    // new URL is genuinely available, never to "" mid-resolve; the
    // previous layer keeps the last successfully decoded hero visible under
    // the current one, so switching entries cross-fades instead of flashing
    // the wallpaper.
    property string currentArtUrl: ""
    property string lastGoodArtUrl: ""

    onMediaArtChanged: {
        if (root.mediaArt !== "") {
            root.currentArtUrl = root.mediaArt;
            return;
        }
        // Empty resolution outcome: fall back to the wallpaper only when the
        // miss is settled (cache knows the title has no hero), not while a
        // SteamGridDB resolve is still in flight.
        let settled = true;
        if (heroData) {
            if (heroData.type === "app" && heroData.title !== ""
                    && sgdbApiKey !== ""
                    && appHeroCache[heroData.title] === undefined) {
                const appArt = appArtworkFor(heroData.storageId);
                if (!(appArt && (appArt.background || appArt.logo))) {
                    settled = false;
                }
            }
        }
        if (settled) {
            root.currentArtUrl = "";
            root.lastGoodArtUrl = "";
        }
    }


    // Underlay: the previous hero stays fully rendered here while the new
    // one decodes, so the background never snaps to the wallpaper between
    // entries.
    Image {
        id: previousArtImage
        anchors.fill: parent
        source: root.lastGoodArtUrl
        fillMode: Image.PreserveAspectCrop
        asynchronous: true
        visible: root.lastGoodArtUrl !== "" && artImage.status !== Image.Ready
        opacity: visible ? 1 : 0
    }

    Image {
        id: artImage
        anchors.fill: parent
        source: root.currentArtUrl
        fillMode: Image.PreserveAspectCrop
        asynchronous: true
        opacity: status === Image.Ready ? 1 : 0
        Behavior on opacity { NumberAnimation { duration: Kirigami.Units.longDuration } }
        onStatusChanged: {
            if (status === Image.Ready && source !== "") {
                root.lastGoodArtUrl = root.currentArtUrl;
            }
        }
    }

    // Base scrim: darken the top (clock/title legibility) and the bottom (rows).
    // Always on; the Appearance toggle only controls the extra edge scrims.
    LinearGradient {
        anchors.fill: parent
        start: Qt.point(0, 0)
        end: Qt.point(0, root.height)
        gradient: Gradient {
            GradientStop { position: 0.0; color: Qt.rgba(0, 0, 0, 0.62) }
            GradientStop { position: 0.35; color: Qt.rgba(0, 0, 0, 0.32) }
            GradientStop { position: 1.0; color: Qt.rgba(0, 0, 0, 0.85) }
        }
    }

    // Right-edge vignette: fades to black toward the right side of the
    // screen so the hero art drops off softly instead of being hard-cut
    // at the screen edge.
    LinearGradient {
        anchors.fill: parent
        start: Qt.point(root.width - Kirigami.Units.gridUnit * 22, 0)
        end: Qt.point(root.width, 0)
        gradient: Gradient {
            GradientStop { position: 0.0; color: Qt.rgba(0, 0, 0, 0) }
            GradientStop { position: 1.0; color: Qt.rgba(0, 0, 0, 0.55) }
        }
    }

    // Left-edge scrim: keeps hero descriptions and the left side of the rows
    // readable over bright artwork, fading smoothly into the art.
    LinearGradient {
        anchors.fill: parent
        visible: root.heroGradientsEnabled
        start: Qt.point(0, 0)
        end: Qt.point(root.width * 0.5, 0)
        gradient: Gradient {
            GradientStop { position: 0.0; color: Qt.rgba(0, 0, 0, 1.0) }
            GradientStop { position: 0.55; color: Qt.rgba(0, 0, 0, 0.64) }
            GradientStop { position: 1.0; color: Qt.rgba(0, 0, 0, 0) }
        }
    }

    // Bottom-edge scrim: anchors the rows and lower UI against bright hero art.
    LinearGradient {
        anchors.fill: parent
        visible: root.heroGradientsEnabled
        start: Qt.point(0, root.height * 0.5)
        end: Qt.point(0, root.height)
        gradient: Gradient {
            GradientStop { position: 0.0; color: Qt.rgba(0, 0, 0, 0) }
            GradientStop { position: 0.55; color: Qt.rgba(0, 0, 0, 0.35) }
            GradientStop { position: 1.0; color: Qt.rgba(0, 0, 0, 0.88) }
        }
    }

    // --- Title / subtitle: upper-left, under the clock --------------------
    property real titleTopMargin: 0
    // Bounds of the gap between the clock and the focused row.
    property real topBoundMargin: 0
    property real rowTopMargin: 0
    readonly property bool textOnlyHero: heroLogo === ""
    readonly property real sideMargin: Kirigami.Units.gridUnit * 4
    // Descriptions/synopses wrap within the left third of the screen.
    readonly property real textColumnWidth: Math.max(Kirigami.Units.gridUnit * 16,
        Math.round(root.width / 3 - root.sideMargin))
    // Keep the logo/icon/title above its description, with the description
    // bottom-anchored just above the focused row (like the top row).
    property real effectiveTopMargin: {
        if (rowTopMargin <= 0) {
            return titleTopMargin;
        }
        const logoHeight = heroLogoImage.visible
            ? heroLogoImage.Layout.preferredHeight + heroLogoImage.Layout.bottomMargin : 0;
        // Kirigami Heading's implicitHeight stays at one line for wrapped
        // text, so use the laid-out height once it is available.
        const contentHeight = logoHeight
            + (titleHeading.visible
                ? Math.max(titleHeading.implicitHeight, titleHeading.height) : 0)
            + (subtitleHeading.visible
                ? Math.max(subtitleHeading.implicitHeight, subtitleHeading.height) : 0)
            + (synopsisHeading.visible
                ? Math.max(synopsisHeading.implicitHeight, synopsisHeading.height)
                    + synopsisHeading.Layout.topMargin : 0);
        if (contentHeight <= 0) {
            return titleTopMargin;
        }
        return Math.max(topBoundMargin,
            rowTopMargin - contentHeight - Kirigami.Units.gridUnit);
    }
    Behavior on effectiveTopMargin { NumberAnimation { duration: BigscreenShell.Settings.reduceMotion ? 0 : 40; easing.type: Easing.OutCubic } }

    ColumnLayout {
        id: infoColumn
        anchors {
            left: parent.left
            top: parent.top
            leftMargin: root.sideMargin
            topMargin: root.effectiveTopMargin
            rightMargin: root.sideMargin
        }
        width: parent.width - root.sideMargin * 2
        spacing: 0

        // Title logo (SGDB logo art for apps; spec `logo` for media when
        // present), falling back to the text title
        Image {
            id: heroLogoImage
            visible: root.heroLogo !== ""
            source: root.heroLogo
            fillMode: Image.PreserveAspectFit
            asynchronous: true
            // Visual scale, unified across media and apps (user request
            // 2026-12-01): every hero logo — SGDB wordmark or media logo —
            // sizes the same way Nuvio's own hero does (live-measured): a
            // fixed WIDTH budget (~27.5% of the column: 25% × 1.1) with the
            // height following the aspect, capped so a portrait logo can't
            // overgrow (10 gridUnits × 1.1). No more fixed-height app branch.
            readonly property real aspect: (source.width > 0 && source.height > 0)
                ? source.width / source.height : 2.0
            readonly property real widthBudget: parent.width * 0.275
            readonly property real maxH: Kirigami.Units.gridUnit * 11
            Layout.preferredHeight: Math.round(Math.min(maxH, widthBudget / Math.max(aspect, 0.3)))
            Layout.preferredWidth: Math.round(Layout.preferredHeight * aspect)
            Layout.alignment: Qt.AlignLeft
            Layout.bottomMargin: visible ? Kirigami.Units.smallSpacing : 0
            // Decode oversized so the scaled render stays sharp
            sourceSize.height: Math.round(Layout.preferredHeight * 2.5)
        }

        Kirigami.Heading {
            id: titleHeading
            level: 1
            font.pixelSize: 40
            font.weight: Font.DemiBold
            color: "white"
            elide: Text.ElideRight
            Layout.fillWidth: true
            visible: root.heroLogo === ""
            text: heroData ? (heroData.title || "") : ""
        }

        Kirigami.Heading {
            id: subtitleHeading
            level: 4
            // App descriptions are 1.5× the level-4 default (1.10 × base);
            // media season/year metadata is doubled and one weight step heavier.
            font.pointSize: Kirigami.Theme.defaultFont.pointSize * 1.10
                * (heroData && heroData.type === "app" ? 1.5 : 2.0)
            font.weight: heroData && heroData.type === "media" ? Font.Medium : Font.Normal
            color: Qt.rgba(1, 1, 1, 0.8)
            wrapMode: Text.WordWrap
            elide: Text.ElideRight
            maximumLineCount: 4
            Layout.fillWidth: false
            Layout.preferredWidth: root.textColumnWidth
            Layout.maximumWidth: root.textColumnWidth
            visible: text !== ""
            text: heroData ? (heroData.subtitle || "") : ""
        }

        // Synopsis (§3 `summary`, §4-lenient): the hero's description line,
        // under the genre/episode subtitle. Media cards only — app cards carry
        // no synopsis, and absent stays absent (§4).
        Kirigami.Heading {
            id: synopsisHeading
            level: 5
            // 50% larger than the level-5 default (1.0 × base).
            font.pointSize: Kirigami.Theme.defaultFont.pointSize * 1.5
            color: Qt.rgba(1, 1, 1, 0.72)
            wrapMode: Text.WordWrap
            elide: Text.ElideRight
            maximumLineCount: 6
            Layout.fillWidth: false
            Layout.preferredWidth: root.textColumnWidth
            Layout.maximumWidth: root.textColumnWidth
            Layout.topMargin: visible ? Kirigami.Units.smallSpacing : 0
            visible: text !== ""
            text: heroData ? (heroData.synopsis || "") : ""
        }
    }

    // --- SteamGridDB resolution ------------------------------------------
    // Cache maps app title → hero url, or "" for a known miss. Persisted in
    // the applet config so lookups learned once are instant from then on.
    property var pendingSubtitles: ({})
    property var appSystemCache: ({})

    function hasGameCategory(categories) {
        if (!categories) {
            return false;
        }
        if (typeof categories === "string") {
            return /(^|[;,\s])game([;,\s]|$)/i.test(categories);
        }
        if (typeof categories.length === "number") {
            for (let i = 0; i < categories.length; ++i) {
                if (/^game$/i.test(String(categories[i]).trim())) {
                    return true;
                }
            }
        }
        return /(^|[;,\s])game([;,\s]|$)/i.test(String(categories));
    }

    function appMetadataForStorageId(storageId) {
        const list = Plasmoid.applicationListModel;
        if (!list || !storageId) {
            return null;
        }
        try {
            return list.itemMapForStorageId ? list.itemMapForStorageId(storageId) : null;
        } catch (e) {
            return null;
        }
    }

    function appIsSystem(storageId) {
        if (!storageId) {
            return false;
        }
        if (appSystemCache[storageId] !== undefined) {
            return appSystemCache[storageId];
        }
        const meta = appMetadataForStorageId(storageId);
        if (!meta) {
            return false;
        }
        const isSystem = !hasGameCategory(meta.categories);
        appSystemCache[storageId] = isSystem;
        return isSystem;
    }

    // System/desktop applications do not get automatic SGDB artwork; games
    // still do. An explicit per-app "sgdb" override turns it on or off again.
    function appSgdbEnabled(storageId) {
        const o = storageId ? appOverride(storageId) : null;
        if (o && o.sgdb === true) {
            return true;
        }
        if (o && o.sgdb === false) {
            return false;
        }
        return !appIsSystem(storageId);
    }

    function sgdbEnabledForApp(storageId) {
        return appSgdbEnabled(storageId);
    }

    function rankAutocompleteCandidates(data, title) {
        const target = normalizedEntryName(title);
        const subtitleWords = (pendingSubtitles[title] || "")
            .toLowerCase().split(/[^a-z]+/).filter(w => w.length >= 4);
        const candidates = (data || []).slice(0, 10).map((candidate, index) => {
            const raw = String(candidate.name || "").toLowerCase();
            const normalized = normalizedEntryName(candidate.name || "");
            const base = raw.indexOf(target) === -1 ? 9
                : raw === target ? 0
                : normalized === target ? 2
                : normalized.indexOf(target) === 0 ? 3 : 4;
            const relevant = subtitleWords.some(w => raw.includes(w.slice(0, 4)));
            return { id: candidate.id, rank: base * 2 - (relevant ? 3 : 0), index: index };
        });
        candidates.sort((a, b) => a.rank - b.rank || a.index - b.index);
        return candidates.map(c => c.id);
    }

    Component.onCompleted: {
        currentArtUrl = mediaArt;
        loadHeroMap();
        loadTileMap();
    }

    function loadHeroMap() {
        try {
            const saved = JSON.parse(Plasmoid.configuration.sgdbHeroMap || "{}");
            // Version bump: drop cached results from older matching logic so
            // they retry with the phrase-first ranked search.
            const stale = saved["_v"] !== 9;
            for (const title in saved) {
                if (title === "_v") continue;
                if (stale) continue;
                appHeroCache[title] = saved[title];
            }
            if (stale) saveHeroMap();
        } catch (e) { /* corrupt map: ignore */ }
        prefetchTimer.restart();
    }

    function saveHeroMap() {
        appHeroCache["_v"] = 9;
        Plasmoid.configuration.sgdbHeroMap = JSON.stringify(appHeroCache);
        cacheVersion++;
    }

    // Clean a term into a plausible game/storefront search phrase: drop
    // parenthesised/bracketed qualifiers and common non-game suffixes.
    function heroSearchTerm(term) {
        return term
            .replace(/[\(\[].*?[\)\]]/g, " ")
            .replace(/\b(Browser|Player|Manager|Client|Launcher|Edition|App)\b/g, " ")
            .replace(/\s+/g, " ").trim();
    }

    // SGDB entry names carry type suffixes like "Dolphin (Program)"; strip
    // them so "Dolphin" matches the file-manager program entry exactly.
    function normalizedEntryName(name) {
        return name.replace(/[\(\[].*?[\)\]]/g, " ").replace(/\s+/g, " ").trim().toLowerCase();
    }

    function resolveAppHero(title, subtitle, storageId) {
        if (sgdbApiKey === "" || title === "" || resolvingFor === title
                || appHeroCache[title] !== undefined
                || !appSgdbEnabled(storageId)) {
            return;
        }
        pendingSubtitles[title] = subtitle || pendingSubtitles[title] || "";
        resolvingFor = title;
        // Phrase-first: the app's own description disambiguates ("Dolphin"
        // + "File Manager" lands on the file manager's program entry); the
        // plain title search is the fallback phase.
        const phases = [];
        if (pendingSubtitles[title] !== "") {
            phases.push(heroSearchTerm(title + " " + pendingSubtitles[title]));
        }
        phases.push(heroSearchTerm(title));
        searchHeroesFor(title, phases, 0);
    }

    // Walks the ranked candidates of phases[phaseIndex]; on exhaustion
    // moves to the next phrase phase.
    function searchHeroesFor(title, phases, phaseIndex) {
        const term = phases[phaseIndex];
        const url = "https://www.steamgriddb.com/api/v2/search/autocomplete/" +
            encodeURIComponent(term);
        const xhr = new XMLHttpRequest();
        xhr.open("GET", url);
        xhr.setRequestHeader("Authorization", "Bearer " + sgdbApiKey);
        xhr.onreadystatechange = function() {
            if (xhr.readyState !== XMLHttpRequest.DONE) return;
            let ranked = [];
            try {
                const resp = JSON.parse(xhr.responseText);
                if (resp.success && resp.data && resp.data.length > 0) {
                    ranked = rankAutocompleteCandidates(resp.data, title);
                }
            } catch (e) { /* fall through */ }
            if (ranked.length > 0) {
                fetchHeroForGame(title, ranked, 0, phases, phaseIndex);
            } else {
                nextHeroPhase(title, phases, phaseIndex);
            }
        };
        xhr.send();
    }

    function nextHeroPhase(title, phases, phaseIndex) {
        if (phaseIndex + 1 < phases.length) {
            searchHeroesFor(title, phases, phaseIndex + 1);
        } else {
            resolvingFor = "";
            appHeroCache[title] = { h: "", l: "" }; // known miss: don't refetch
            saveHeroMap();
        }
    }

    function fetchHeroForGame(title, candidateIds, candidateIndex, phases, phaseIndex) {
        if (candidateIndex >= candidateIds.length) {
            if (appHeroCache[title] === undefined) {
                appHeroCache[title] = { h: "", l: "" }; // known miss
                saveHeroMap();
            }
            nextHeroPhase(title, phases, phaseIndex);
            return;
        }
        const xhr = new XMLHttpRequest();
        // /heroes/game/ takes the SGDB internal id that autocomplete returns
        // (unlike /heroes/steam/, which takes Steam appids)
        xhr.open("GET", "https://www.steamgriddb.com/api/v2/heroes/game/" + candidateIds[candidateIndex]);
        xhr.setRequestHeader("Authorization", "Bearer " + sgdbApiKey);
        xhr.onreadystatechange = function() {
            if (xhr.readyState !== XMLHttpRequest.DONE) return;
            let found = null;
            try {
                const resp = JSON.parse(xhr.responseText);
                if (resp.success && resp.data && resp.data.length > 0) {
                    // Prefer a real, crisp backdrop: official style first,
                    // then community score, then the widest image (skipping
                    // joke/NSFW and animated assets, and anything < 1600px).
                    let best = null;
                    for (const candidate of resp.data) {
                        if (candidate.width < 1600) continue;
                        if (candidate.humor || candidate.nsfw) continue;
                        if ((candidate.mime || "").includes("gif")) continue;
                        const official = candidate.style === "official" ? 0 : 1;
                        if (!best
                            || official < (best.style === "official" ? 0 : 1)
                            || (official === (best.style === "official" ? 0 : 1)
                                && ((candidate.score || 0) > (best.score || 0)
                                    || ((candidate.score || 0) === (best.score || 0)
                                        && candidate.width > best.width)))) {
                            best = candidate;
                        }
                    }
                    found = best ? best.url : null;
                }
            } catch (e) { /* fall through */ }
            if (found !== null) {
                const previous = appHeroCache[title];
                appHeroCache[title] = { h: found, l: (previous && previous.l) || "" };
                saveHeroMap();
                fetchLogoForGame(title, candidateIds[candidateIndex]);
                resolvingFor = "";
            } else {
                fetchHeroForGame(title, candidateIds, candidateIndex + 1, phases, phaseIndex);
            }
        };
        xhr.send();
    }

    function fetchLogoForGame(title, gameId) {
        const xhr = new XMLHttpRequest();
        xhr.open("GET", "https://www.steamgriddb.com/api/v2/logos/game/" + gameId);
        xhr.setRequestHeader("Authorization", "Bearer " + sgdbApiKey);
        xhr.onreadystatechange = function() {
            if (xhr.readyState !== XMLHttpRequest.DONE) return;
            let logo = "";
            try {
                const resp = JSON.parse(xhr.responseText);
                if (resp.success && resp.data && resp.data.length > 0) {
                    // Official first, then widest; skip joke/NSFW/animated
                    let best = null;
                    for (const candidate of resp.data) {
                        if (candidate.width < 400) continue;
                        if (candidate.humor || candidate.nsfw) continue;
                        if ((candidate.mime || "").includes("gif")) continue;
                        const official = candidate.style === "official" ? 0 : 1;
                        if (!best
                            || official < (best.style === "official" ? 0 : 1)
                            || (official === (best.style === "official" ? 0 : 1)
                                && candidate.width > best.width)) {
                            best = candidate;
                        }
                    }
                    logo = best ? best.url : "";
                }
            } catch (e) { /* no logo: keep text title */ }
            if (appHeroCache[title] === undefined) {
                appHeroCache[title] = { h: "", l: logo };
            } else {
                appHeroCache[title].l = logo;
            }
            saveHeroMap();
        };
        xhr.send();
    }

    // Prefetch: resolve heroes for every installed app shortly after the
    // shell starts, staggered so browsing the app rows later is instant.
    property bool prefetchDone: false

    Timer {
        id: prefetchTimer
        interval: 600
        repeat: true
        property int nextIndex: 0
        onTriggered: {
            if (sgdbApiKey === "") {
                stop();
                root.prefetchDone = true;
                return;
            }
            const list = Plasmoid.applicationListModel;
            const total = list.rowCount ? list.rowCount() : 0;
            if (nextIndex >= total) {
                stop();
                root.prefetchDone = true;
                if (Plasmoid.configuration.showTileArt && sgdbApiKey !== "") {
                    tilePrefetchTimer.restart();
                }
                return;
            }
            const map = list.itemMap(nextIndex) || {};
            const title = map.name || "";
            nextIndex++;
            const appArt = appArtworkFor(map.storageId);
            if (title !== "" && !(appArt && (appArt.background || appArt.logo))
                    && appSgdbEnabled(map.storageId)) {
                pendingSubtitles[title] = map.comment || pendingSubtitles[title] || "";
                if (appHeroCache[title] === undefined) {
                    resolveAppHero(title, map.comment || "", map.storageId || "");
                }
            }
        }
    }
}
