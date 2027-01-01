// SPDX-FileCopyrightText: 2026 Bigscreen DX Agent <agent@plasma-bigscreen-dx.local>
// SPDX-License-Identifier: GPL-2.0-or-later

// Weather line for the home header, powered by Open-Meteo (https://open-meteo.com):
// a free, no-API-key forecast service. The configured location string is
// resolved once via Open-Meteo's geocoding endpoint; the resolved coordinates
// are kept for the shell session and the forecast is refreshed every 30 min.
// Unreachable service or an unknown city simply hides the line (no noise).

import QtQuick
import QtQml

import org.kde.kirigami as Kirigami
import org.kde.plasma.plasmoid
import org.kde.plasma.clock

Item {
    id: root

    readonly property bool available: showWeather && hasData
    readonly property bool showWeather: Plasmoid.configuration.showWeather
    readonly property string configuredLocation: Plasmoid.configuration.weatherLocation.trim()
    readonly property bool useFahrenheit: Plasmoid.configuration.weatherUnits === "fahrenheit"
    readonly property bool showLocation: Plasmoid.configuration.showWeatherLocation

    // Resolved place name from the geocode result (cleaner than the raw
    // input, which may carry state/country suffixes); falls back to the
    // user's typed string until a geocode succeeds.
    property string resolvedLocation: ""

    // Display model
    property string temperatureText: ""
    property string conditionIcon: ""
    property string conditionText: ""
    readonly property string conditionIconSource: conditionIcon === ""
        ? ""
        : Qt.resolvedUrl("../../icons/weather/" + conditionIcon + ".svg")
    readonly property bool hasData: temperatureText !== ""
    readonly property string displayLocation: showLocation && resolvedLocation !== "" ? resolvedLocation : ""

    // Geocode state
    property real latitude: 0
    property real longitude: 0
    property bool geocodePending: false
    property string geocodedFor: "" // location string the coords belong to

    Timer {
        id: refreshTimer
        interval: 30 * 60 * 1000
        repeat: true
        running: root.showWeather && root.configuredLocation !== ""
        onTriggered: root.refreshWeather()
    }

    onConfiguredLocationChanged: {
        // New location: drop everything and re-resolve promptly.
        latitude = 0;
        longitude = 0;
        temperatureText = "";
        conditionIcon = "";
        conditionText = "";
        resolvedLocation = "";
        geocodeTimer.restart();
        refreshTimer.restart();
    }
    onUseFahrenheitChanged: refreshWeather()

    Timer {
        id: geocodeTimer
        interval: 2000 // let the user finish typing before firing a request
        onTriggered: root.refreshGeocode()
    }

    Component.onCompleted: {
        if (configuredLocation !== "") {
            refreshGeocode();
        }
    }

    function refreshGeocode() {
        if (configuredLocation === "") {
            return;
        }
        if (configuredLocation === geocodedFor) {
            refreshWeather();
            return;
        }
        geocodePending = true;
        const url = "https://geocoding-api.open-meteo.com/v1/search?name=" +
            encodeURIComponent(configuredLocation) + "&count=1&language=en&format=json";
        const xhr = new XMLHttpRequest();
        xhr.open("GET", url);
        xhr.onreadystatechange = function() {
            if (xhr.readyState !== XMLHttpRequest.DONE) {
                return;
            }
            geocodePending = false;
            try {
                const resp = JSON.parse(xhr.responseText);
                if (resp.results && resp.results.length > 0) {
                    latitude = resp.results[0].latitude;
                    longitude = resp.results[0].longitude;
                    // "City, ST" — abbreviated state/territory where known
                    const city = resp.results[0].name;
                    const region = abbreviateRegion(resp.results[0].admin1);
                    resolvedLocation = region ? (city + ", " + region) : city;
                    geocodedFor = configuredLocation;
                    refreshWeather();
                } else {
                    console.warn("Weather: no geocode results for", configuredLocation);
                }
            } catch (e) {
                console.warn("Weather: geocode failed:", e);
            }
        };
        xhr.send();
    }

    function refreshWeather() {
        // Coords are 0/0-checked; a resolved geocode always sets both (and
        // geocodedFor), so a non-empty geocodedFor is the “have coords” flag.
        if (geocodePending || configuredLocation === "" || geocodedFor === "") {
            return;
        }
        const url = "https://api.open-meteo.com/v1/forecast?latitude=" + latitude +
            "&longitude=" + longitude +
            "&current=temperature_2m,weather_code,is_day" +
            "&temperature_unit=" + (useFahrenheit ? "fahrenheit" : "celsius") +
            "&timezone=auto";
        const xhr = new XMLHttpRequest();
        xhr.open("GET", url);
        xhr.onreadystatechange = function() {
            if (xhr.readyState !== XMLHttpRequest.DONE) {
                return;
            }
            try {
                const resp = JSON.parse(xhr.responseText);
                console.warn("[Weather] forecast status:", xhr.status);
                if (resp.current && typeof resp.current.temperature_2m === "number") {
                    // Unit is always spelled out per the user's preference
                    // ("49°F" / "8°C"), not just the degree symbol.
                    temperatureText = i18nc("temperature", "%1°%2",
                        Math.round(resp.current.temperature_2m),
                        useFahrenheit ? "F" : "C");
                    const code = resp.current.weather_code;
                    conditionIcon = wmoIcon(code, resp.current.is_day === 1);
                    conditionText = wmoText(code);
                }
            } catch (e) {
                console.warn("Weather: forecast failed:", e);
            }
        };
        xhr.send();
    }

    // US state/territory abbreviations (Open-Meteo only supplies the full
    // admin1 name); anything outside the map keeps its full name.
    function abbreviateRegion(name) {
        if (!name) return name;
        const abbrev = {
            "Alabama": "AL", "Alaska": "AK", "Arizona": "AZ", "Arkansas": "AR",
            "California": "CA", "Colorado": "CO", "Connecticut": "CT",
            "Delaware": "DE", "Florida": "FL", "Georgia": "GA", "Hawaii": "HI",
            "Idaho": "ID", "Illinois": "IL", "Indiana": "IN", "Iowa": "IA",
            "Kansas": "KS", "Kentucky": "KY", "Louisiana": "LA", "Maine": "ME",
            "Maryland": "MD", "Massachusetts": "MA", "Michigan": "MI",
            "Minnesota": "MN", "Mississippi": "MS", "Missouri": "MO",
            "Montana": "MT", "Nebraska": "NE", "Nevada": "NV",
            "New Hampshire": "NH", "New Jersey": "NJ", "New Mexico": "NM",
            "New York": "NY", "North Carolina": "NC", "North Dakota": "ND",
            "Ohio": "OH", "Oklahoma": "OK", "Oregon": "OR",
            "Pennsylvania": "PA", "Rhode Island": "RI", "South Carolina": "SC",
            "South Dakota": "SD", "Tennessee": "TN", "Texas": "TX", "Utah": "UT",
            "Vermont": "VT", "Virginia": "VA", "Washington": "WA",
            "West Virginia": "WV", "Wisconsin": "WI", "Wyoming": "WY",
            "District of Columbia": "DC",
            "American Samoa": "AS", "Guam": "GU",
            "Northern Mariana Islands": "MP", "Puerto Rico": "PR",
            "U.S. Virgin Islands": "VI"
        };
        return abbrev[name] || name;
    }

    // WMO weather interpretation codes (0-99) → bundled Breeze weather
    // icons. Bundling the SVGs keeps them independent of the active system
    // icon theme (third-party themes may alias weather-* to a single generic
    // app icon). Breeze names the plain clear/cloud variants as day icons and
    // appends "-day"/"-night" to precipitation and storm variants.
    function wmoIcon(code, isDay) {
        const nightSuffix = isDay ? "" : "-night";
        const dayNightSuffix = isDay ? "-day" : "-night";
        if (code === 0) return "weather-clear" + nightSuffix;
        if (code === 1 || code === 2) return "weather-few-clouds" + nightSuffix;
        if (code === 3) return "weather-clouds" + nightSuffix;
        if (code === 45 || code === 48) return "weather-fog";
        if (code >= 51 && code <= 57) return "weather-showers-scattered" + dayNightSuffix;
        if (code >= 61 && code <= 65) return "weather-showers" + dayNightSuffix;
        if (code === 66 || code === 67) return "weather-freezing-rain" + dayNightSuffix;
        if (code >= 71 && code <= 77) return "weather-snow" + dayNightSuffix;
        if (code >= 80 && code <= 82) return "weather-showers" + dayNightSuffix;
        if (code === 85 || code === 86) return "weather-snow" + dayNightSuffix;
        if (code >= 95 && code <= 99) return "weather-storm" + dayNightSuffix;
        return "weather-clouds" + nightSuffix;
    }

    function wmoText(code) {
        if (code === 0) return i18n("Clear");
        if (code === 1 || code === 2) return i18n("Partly cloudy");
        if (code === 3) return i18n("Cloudy");
        if (code === 45 || code === 48) return i18n("Fog");
        if ((code >= 51 && code <= 57)) return i18n("Drizzle");
        if ((code >= 61 && code <= 65)) return i18n("Rain");
        if (code === 66 || code === 67) return i18n("Freezing rain");
        if ((code >= 71 && code <= 77) || code === 85 || code === 86) return i18n("Snow");
        if ((code >= 80 && code <= 82)) return i18n("Showers");
        if (code === 95) return i18n("Thunderstorm");
        if (code === 96 || code === 99) return i18n("Thunderstorm with hail");
        return "";
    }

    implicitWidth: row.implicitWidth
    implicitHeight: row.implicitHeight

    // Line: "City, State  49°F" followed by the bundled weather-condition
    // icon. The label color matches the clock/date styling of the header.
    property color labelColor: "white"

    // Scales the label sizes along with the clock size setting (see Clock.qml).
    property real textScale: 1

    Row {
        id: row
        spacing: Kirigami.Units.smallSpacing

        Kirigami.Heading {
            anchors.verticalCenter: parent.verticalCenter
            level: 3
            font.pixelSize: Math.round(22 * root.textScale)
            color: root.labelColor
            visible: root.displayLocation !== ""
            text: root.displayLocation
        }

        Kirigami.Heading {
            anchors.verticalCenter: parent.verticalCenter
            level: 3
            font.pixelSize: Math.round(22 * root.textScale)
            color: root.labelColor
            text: root.temperatureText
        }

        Image {
            anchors.verticalCenter: parent.verticalCenter
            source: root.conditionIconSource
            visible: root.conditionIcon !== ""
            width: Math.round(24 * root.textScale)
            height: width
            fillMode: Image.PreserveAspectFit
            sourceSize.width: Math.round(72 * root.textScale)
            sourceSize.height: Math.round(72 * root.textScale)
            smooth: true
            Accessible.name: root.conditionText
        }
    }
}
