# Bigscreen App Artwork

Application artwork lets a launcher entry provide its own hero/background,
logo, and grid tile images instead of relying on generated artwork or a manual
when **Customize Images…** override is used.

The contract is deliberately small:

- an app is identified by its stable desktop ID (`org.example.App.desktop`);
- artwork is referenced by `file://`, `http://`, or `https://` URI;
- the artwork roles are `background`, `logo`, `tile.landscape`, and
  `tile.portrait`;
- an install-time manifest is the normal path; a D-Bus method handles runtime
  changes.

There is no image upload protocol. Bigscreen DX reads or fetches the referenced
images and falls back to other artwork sources when a role is absent or invalid.

## Image formats

The API accepts image URIs, not MIME types or file extensions, and does not
transcode artwork. Bigscreen DX passes the URI to Qt Quick's `Image` loader, so
any format supported by the system's installed Qt image-format plugins can be
decoded. The current Fedora build (Qt 6.12) includes PNG, JPEG, WebP, SVG/SVGZ,
AVIF, GIF, BMP, TIFF, ICO, HEIF/HEIC, JPEG XL, QOI, TGA, PSD, EXR, and HDR,
among others (`QImageReader::supportedImageFormats()`).

For portable manifests, prefer:

- **PNG, JPEG, WebP** for `background` and tile images
- **SVG** for `logo` wordmarks
- **PNG or SVG** for logos that need transparent backgrounds

`background` and `logo` are decoded directly; tiles set an explicit `sourceSize`
from the card dimensions. Images are cropped with `PreserveAspectCrop` for the
hero backdrop and grid tiles, while logos use `PreserveAspectFit` so their
aspect ratio is retained. Animated formats (GIF, animated WebP/AVIF) render
only a static frame because the artwork surfaces use `Image`, not
`AnimatedImage`. Optional formats such as AVIF, HEIF, JPEG XL, and EXR only
work when their Qt image-format plugin is installed.

## Install-time manifest

An application can point to a JSON manifest from the **desktop entry** with the
custom key `X-Bigscreen-Artwork`:

```ini
[Desktop Entry]
Type=Application
Name=Example Player
Exec=example-player
Icon=example-player
X-Bigscreen-Artwork=file:///usr/share/example-player/artwork.json
```

The value may be a local `file://` URI or a remote `http://`/`https://` URI.
Relative image paths inside a manifest are resolved against the manifest's own
URL, so an installed manifest stays relocatable:

```json
{
  "version": 1,
  "background": "assets/hero.jpg",
  "logo": "assets/logo.svg",
  "tile": {
    "landscape": "assets/tile-16x9.webp",
    "portrait": "assets/tile-2x3.webp"
  }
}
```

Roles:

| Role | Shape | Used for |
| --- | --- | --- |
| `background` | 16:9 landscape | Homescreen immersive hero backdrop |
| `logo` | Transparent PNG/SVG wordmark | Hero title treatment; its aspect ratio is preserved |
| `tile.landscape` | 16:9 landscape | Landscape launcher grid card |
| `tile.portrait` | 2:3 portrait | Portrait/vertical launcher grid card; stored and exposed for vertical grid layouts |

Missing roles are ignored. An image URI must use `file`, `http`, or `https`;
other schemes are rejected. Manifests are limited to 512 KiB. The manifest is
read synchronously for local files and fetched asynchronously for remote URLs;
local manifests are watched for changes.

Bigscreen DX reads the key from the installed desktop service. Packaging that
runs in a sandbox should either export the manifest and assets to a
host-readable path or use the runtime API below.

## Runtime updates

Running apps can update the same roles over the existing session D-Bus service:

```text
Service:   org.kde.biglauncher
Path:      /BigLauncher
Interface: org.kde.biglauncher

setAppArtwork(appId: string, artwork: a{sv})
clearAppArtwork(appId: string)
appArtwork(appId: string) -> a{sv}
```

`artwork` has the same structure as the manifest body (`background`, `logo`,
and a nested `tile` map with `landscape`/`portrait`). The flat keys
`tileLandscape` and `tilePortrait` are also accepted. `setAppArtwork` replaces
the app's runtime entry; an empty map or `clearAppArtwork` removes it. Runtime
roles are persisted per user in:

```text
$XDG_DATA_HOME/bigscreen-dx/artwork/runtime.json
```

Qt example:

```cpp
QVariantMap artwork;
artwork.insert(QStringLiteral("background"), QStringLiteral("file:///home/me/.local/share/example/hero.jpg"));
artwork.insert(QStringLiteral("logo"), QStringLiteral("https://example.org/logo.svg"));
artwork.insert(QStringLiteral("tile"), QVariantMap{
    {QStringLiteral("landscape"), QStringLiteral("file:///home/me/.local/share/example/tile-wide.webp")},
    {QStringLiteral("portrait"), QStringLiteral("file:///home/me/.local/share/example/tile-tall.webp")}
});

QDBusMessage message = QDBusMessage::createMethodCall(
    QStringLiteral("org.kde.biglauncher"),
    QStringLiteral("/BigLauncher"),
    QStringLiteral("org.kde.biglauncher"),
    QStringLiteral("setAppArtwork"));
message << QStringLiteral("org.example.App.desktop") << artwork;
QDBusConnection::sessionBus().send(message);
```

The service is session-local; no extra authentication is imposed beyond the
user's D-Bus session.

## Resolution order

Bigscreen DX resolves each role in this order:

1. Explicit user override from **Customize Images…** (user setting wins; Reset
   to Default returns to the app-provided art)
2. Runtime artwork set through D-Bus
3. Install-time manifest from `X-Bigscreen-Artwork`
4. Generated/cached artwork (including the optional SteamGridDB source)
5. App icon or placeholder

The SGDB enabled/disabled switch only controls generated SGDB artwork; explicit
user overrides and app-provided artwork continue to display regardless of that
switch. The current launcher grid is landscape, so it requests the landscape
role; portrait artwork is supported by the provider and Customize Images UI
for vertical grid views.
