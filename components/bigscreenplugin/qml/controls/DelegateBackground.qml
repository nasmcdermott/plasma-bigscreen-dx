// SPDX-FileCopyrightText: 2025 Devin Lin <devin@kde.org>
// SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as QQC2
import QtQuick.Effects

import org.kde.kirigami as Kirigami
import org.kde.bigscreen.shell as BigscreenShell

Item {
    id: root
    property var control

    // Whether the background is visually raised.
    property bool raisedBackground: true

    // The corner radius of the background.
    property int radius: Kirigami.Units.cornerRadius

    // Whether the background is highlighted. By default, this is when the control is focused.
    property bool highlighted: control && ("activeFocus" in control) && control.activeFocus

    // Whether just the border is highlighted. By default, this is the same as highlighted.
    property bool borderHighlighted: highlighted

    // Whether the background highlight color should be translucent.
    property bool translucentHighlight: false

    // Whether to use the theme's alternate background color for differentiation. Only applicable when raisedBackground = true.
    property bool alternateBackgroundColor: false

    readonly property bool focusBackgroundEnabled: BigscreenShell.Settings.focusBackgroundEnabled
    readonly property bool hovered: control && ("hovered" in control) && control.hovered
    readonly property bool highlightFillActive: highlighted && focusBackgroundEnabled
    readonly property bool isLightTheme: Kirigami.Theme.backgroundColor.hslLightness > 0.5
    readonly property color backgroundNeutralColor: alternateBackgroundColor ? Kirigami.Theme.alternateBackgroundColor : Kirigami.Theme.backgroundColor
    readonly property color borderNeutralColor: isLightTheme ? Qt.darker(backgroundNeutralColor, 1.2) : 'transparent'
    readonly property color borderHighlightColor: Kirigami.Theme.highlightColor
    readonly property int borderHighlightWidth: 2
    readonly property int borderNeutralWidth: isLightTheme ? 1 : 0

    function _linearizeChannel(value) {
        return value <= 0.04045 ? value / 12.92 : Math.pow((value + 0.055) / 1.055, 2.4);
    }

    function _relativeLuminance(color) {
        return 0.2126 * _linearizeChannel(color.r)
            + 0.7152 * _linearizeChannel(color.g)
            + 0.0722 * _linearizeChannel(color.b);
    }

    function _blend(base, overlay, amount) {
        const alpha = Math.max(0, Math.min(1, amount * overlay.a));
        return Qt.rgba(base.r * (1 - alpha) + overlay.r * alpha,
                       base.g * (1 - alpha) + overlay.g * alpha,
                       base.b * (1 - alpha) + overlay.b * alpha);
    }

    // A bright accent (white, yellow, pale tones) is a light wash: invert
    // foreground text/icons to black even on flat translucent highlights.
    // Default Bigscreen blue is ~0.37, white is 1.0.
    readonly property real accentLuminance: root._relativeLuminance(Kirigami.Theme.highlightColor)
    readonly property bool brightAccent: root.accentLuminance > 0.5

    // Raised rows use the existing subtle wash. Flat/translucent controls
    // (top-bar icon buttons, selected sidebar rows) get a stronger fill for
    // bright accents so the inverted black content remains readable.
    readonly property real highlightFillAlpha: root.translucentHighlight
        ? (root.brightAccent ? 0.62 : 0.2)
        : 0.28

    // Focus/highlight colors always come from the palette highlight
    // (KColorScheme Selection/NormalBackground, i.e. the accent color).
    // Do not derive the border hue from activeBackgroundColor here:
    // KColorScheme::ActiveBackground mixes in ForegroundActive, which
    // made raised delegates use a different (often pink/purple) hue than
    // the sidebar highlight.
    readonly property color backgroundHighlightColor: {
        const highlight = Kirigami.Theme.highlightColor
        return Qt.rgba(highlight.r, highlight.g, highlight.b, root.highlightFillAlpha)
    }

    // Effective color of the accent wash for contrast purposes. Raised frames
    // are also rendered through the MultiEffect shadow source, so their wash
    // is composited twice; account for that when deciding text/icon color.
    readonly property color effectiveHighlightBackground: {
        const highlight = Kirigami.Theme.highlightColor;
        const first = root._blend(root.backgroundNeutralColor, highlight, root.highlightFillAlpha);
        return root.raisedBackground ? root._blend(first, highlight, root.highlightFillAlpha) : first;
    }

    // WCAG relative luminance threshold where black and white foregrounds have
    // equal contrast is ~0.179. Bright accents always invert; otherwise use
    // black only when the resulting wash itself is bright enough.
    readonly property bool useDarkContent: root.brightAccent
        || root._relativeLuminance(root.effectiveHighlightBackground) > 0.179
    readonly property color contentColor: root.useDarkContent ? "#000000" : "#ffffff"
    readonly property color secondaryContentColor: Qt.rgba(root.contentColor.r,
        root.contentColor.g, root.contentColor.b, 0.72)
    readonly property bool hasAccentBackground: root.highlightFillActive

    Rectangle {
        id: frame
        anchors.fill: parent

        border.width: root.borderHighlighted ? root.borderHighlightWidth : root.borderNeutralWidth
        border.color: {
            (root.borderHighlighted)
                ? root.borderHighlightColor
            : (root.raisedBackground ? root.borderNeutralColor : 'transparent')
        }

        color: {
            root.highlightFillActive
                ? root.backgroundHighlightColor
            : (root.raisedBackground ? root.backgroundNeutralColor : 'transparent')
        }

        radius: root.radius
    }

    MultiEffect {
        id: frameShadow
        visible: root.raisedBackground

        anchors.fill: frame
        source: frame
        blurMax: 16
        shadowEnabled: true
        shadowOpacity: 0.6
        shadowColor: Qt.darker(frame.color, 1.7)
    }
}
