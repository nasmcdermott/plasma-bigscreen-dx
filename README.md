<!--
- SPDX-FileCopyrightText: None
- SPDX-License-Identifier: CC0-1.0
-->

# Plasma Bigscreen DX

This repository contains shell components for Plasma Bigscreen DX.
Original
* Project page: [plasma-bigscreen.org](https://plasma-bigscreen.org)
* Repository: [invent.kde.org/plasma/plasma-bigscreen](https://invent.kde.org/plasma/plasma-bigscreen)
* Documentation: [plasma-bigscreen.org/docs](https://plasma-bigscreen.org/docs/)
* Wiki: [userbase.kde.org/Plasma_Bigscreen](https://userbase.kde.org/Plasma_Bigscreen)
* Development channel: [matrix.to/#/#plasma-bigscreen:kde.org](https://matrix.to/#/#plasma-bigscreen:kde.org)

Plasma Bigscreen is a user-friendly, open-source, Wayland desktop environment designed for devices like HTPCs and SBCs connected to TVs and projectors. It provides an intuitive experience that allows for easy navigation from a distance using remote controls. Discover an engaging environment that adapts to your preferences, offering the safety and privacy protection that come with free and open source software!

**Plasma Bigscreen DX** is a TV-first fork of Plasma Bigscreen that expands it into a daily-driver HTPC session. It keeps the upstream remote-first shell and adds the features below.

<img src="lookandfeel/contents/splash/images/logo-big.svg" width=100px/>

## DX features

### Homescreen, apps and media

* **Watch Next / Continue Watching and Next up for you** rows consume the Bigscreen Watch Next feed (including the [Waydroid Leanback bridge](docs/waydroid-leanback-bridge.md)), with incremental model updates so rows refresh without rebuilding their delegates, a periodic drift-refresh safety net, and a `tools/watchnext-stamp-bridge.py` helper for producers.
* **Hero artwork and details** show the focused card's artwork, synopsis, genre/episode metadata and a unified logo scale for both media and apps. Hero art is cached and kept on screen across switches; SGDB wordmarks/backgrounds, explicit app artwork and custom images are all supported.
* **Custom artwork everywhere**: the [Bigscreen App Artwork](docs/app-artwork.md) manifest and runtime D-Bus API let applications declare their own hero, logo and tile artwork. App options also accept custom image URLs, and a SteamGridDB API key can be configured for automatic hero, logo and tile art.
* **Favorites and home editing**: Favorites manager with Favorites, Launcher Sections, Hidden Apps and Widgets pages. Toggle Watch Next, Recent, Applications, Games, weather, hero, bold row titles and per-app visibility; reorder favorites; hide/unhide apps; and configure weather location/units and the SGDB key.
* **Launcher and app drawer**: app options include launch, lock/unlock, artwork and custom images. Search launcher plasmoids run through the out-of-process `plasma-bigscreen-launchpad-host` helper; Home closes the launchpad and returns focus to the homescreen. Launch startup feedback is hidden after launch and wheel scrolling is smoothed.

### Widgets and plasmoids

* **Persistent homescreen widgets**: browse and search installed Plasma widgets/plasmoids, add them above the rows, position them freely with the remote, scale them, open their settings, move them and remove them.
* **Clock widget option**: replace the built-in clock with a separate Plasma clock widget; the built-in clock, date, weather and all added widgets can be positioned independently or reset to default placement.
* **Clock and header controls**: clock size, thickness and letter spacing; show/hide clock, seconds and date; weather indicator with bundled Breeze weather icons, location, units and show-location options.

### Customization and settings

* **Expanded Bigscreen Settings**: color scheme picker (including the Bigscreen AMOLED scheme), per-element custom colors, accent color presets and a custom accent-color picker; icon theme, Plasma style and cursor theme pickers.
* **Homescreen appearance**: colored tiles, wallpaper blur, hero gradients, keep home screen in Quick Settings and hide user info in the power menu; focus background wash, focus zoom, search launcher selection and reduce motion.
* **System and navigation settings**: Settings app categories/entry order, window decorations, navigation sounds and rumble intensity, power inhibition, Link Redirector and default web browser, clock/date/timezone controls, screen locking, idle lock/screen-off timers, lock on resume, password requirement, keyboard shortcuts for home overlay/home/search/settings/tasks, and full remote/D-pad navigation through every settings page.
* **Power menu polish**: updated shutdown/restart/exit layout with consistent spacing, alignment and restart-display action.

### Parental controls and security

* **Fire-TV-style PIN pad**: direction keys enter the shown digits (Menu flips 1-4 / 5-8 / 9-0), ✓ submits, Back deletes/closes, and number keys still work. The pad uses directional entry rather than focus navigation.
* **PIN-protected apps**: lock and unlock apps from the app options drawer with PIN verification; the launcher and Settings Security page share the same PIN backend.
* **Admin-gated PIN management**: create, change or reset (Forgot PIN) a PIN through a polkit admin prompt. PINs are stored as PBKDF2-HMAC-SHA512 hashes (120k iterations) at `/etc/plasma-bigscreen-dx/parental-pin.conf`, with legacy user-file verification until the system file exists.

### Input, remote and controller

* **Input handler improvements**: CEC and SDL3 gamepad support, controller cursor navigation driven by arrows/D-pad and the gamepad stick, Speed settings (Slow/Normal/Fast/Very fast), tap-to-click, hold/double-press right-click and drag, pointer-navigation gating, and XDG RemoteDesktop portal reconnect handling.
* **Input settings KCM**: Cursor Navigation speed slider, Gamepad cursor-control gate, controller/remote and HDMI/CEC options, all navigable with the remote. The homescreen Quick Settings surface carries the Cursor Navigation and on-screen keyboard toggles.

### On-screen keyboard (OSK)

* **Hover and focus zoom**: key glyphs/icons zoom on mouse hover and keyboard/remote focus. Only the primary glyph or icon scales; corner labels and the settings icon stay fixed so top-row digits never collide with the focus ring.
* **Bright-accent focus inversion**: when focus background wash is enabled and the accent color is bright (e.g. white), focused keys draw dark content on the bright accent; normal keys stay readable on their own background.
* **DX keyboard style**: `scripts/build-plasma-keyboard.sh` builds and installs the DX `plasma-keyboard-dx` binary, BreezeCentered style, predictive layouts and desktop override, and respawns it through KWin. `scripts/dx-doctor.sh` verifies the keyboard setup (and can `--fix` user-space drift).
* **Desktop mode**: switching to Desktop mode via `plasma-bigscreen-swap-session` forces KWin's virtual keyboard mode to Never, hides the OSK if visible and persists that in `kwinrc`, so the OSK does not pop up in the desktop session; returning to Bigscreen restores its keyboard mode.

### Software Center / Discover

* **Bigscreen Discover**: the homescreen header has a Bigscreen Discover indicator that launches/maximizes `bigscreen-software-center` (`org.kde.plasma.bigscreen.softwarecenter.desktop`).
* **Installed alongside DX**: both the APT and Copr packages depend on `bigscreen-software-center`, so installing/upgrading `plasma-bigscreen-dx` pulls the software center from the same repository automatically.

## Install & updates

The DX session ships as an RPM on Fedora Copr and as a `.deb` in the Debian
APT repository. Installing it conflicts with (and replaces) the stock
`plasma-bigscreen` session package and switches your TV's desktop session to
this fork. `bigscreen-software-center` is installed as a dependency.

```bash
# Fedora (RPM)
sudo dnf copr enable nasmcdermott/plasma-bigscreen-dx
sudo dnf install plasma-bigscreen-dx

# Debian sid / forky (APT, amd64) — built against Debian sid dependencies
sudo curl -fsSL https://nasmcdermott.github.io/packages/apt/KEY.gpg \
  -o /usr/share/keyrings/nasmcdermott.gpg
echo "deb [signed-by=/usr/share/keyrings/nasmcdermott.gpg] https://nasmcdermott.github.io/packages/apt sid main" \
  | sudo tee /etc/apt/sources.list.d/nasmcdermott.list >/dev/null
sudo apt update
sudo apt install plasma-bigscreen-dx
```

DX requires Qt ≥ 6.11 and Plasma ≥ 6.7; Debian 13 (trixie) ships older
versions and is not supported. The signed repository also carries
`bigscreen-ui` and `bigscreen-software-center`; the DX package provides
`qml6-module-org-kde-bigscreen` in place of the stock Debian provider.

RPMs (DX and software center) are built automatically from tagged releases by
[Fedora Copr](https://copr.fedorainfracloud.org/coprs/nasmcdermott/), with both
packages published in the `nasmcdermott/plasma-bigscreen-dx` Copr project.
Debian/Ubuntu packages for DX are built from tagged releases in a Debian sid
container with `packages/scripts/build-dx-deb.sh` and committed under
`packages/deb/`; CI verifies their checksums, builds the current
`bigscreen-software-center` master as a `.deb`, signs the APT repository and
publishes it to the
[nasmcdermott packages repository](https://github.com/nasmcdermott/packages).
The `.deb` is built locally because the sid build is too heavy for GitHub
runners. Flatpak is not applicable for DX: DX *is* the desktop session, not a
sandboxable app.

### Locations

* [components](components) - Shell components & controls libraries
* [containments](containments) - Shell components (homescreen)
* [docs](docs) - App Artwork, Waydroid Leanback bridge and UI design notes
* [envmanager](envmanager) - Utility that sets Plasma configuration
* [inputhandler](inputhandler) - Daemon that interprets controllers and TV remotes as keyboard input
* [kcms](kcms) - Settings modules (appearance, display, input, security, webapps, network, wallpaper, audio, KDE Connect)
* [lookandfeel](lookandfeel/contents) - Plasma look-and-feel package
* [patches](patches) - DX patches for `plasma-keyboard` (centered candidates, predictive layouts, key states)
* [scripts](scripts) - DX keyboard build/install script and `dx-doctor.sh`
* [settingsapp](settingsapp) - The standalone settings application
* [shell](shell) - Plasma shell package, provides implementations for applet and containment configuration dialogs
* [tests](tests) - Unit and fixture tests
* [tools](tools) - Parental PIN setup and Watch Next bridge helpers
* [uvcviewer](uvcviewer) - Standalone application to view camera input, paired with a UVC adapter it can view input from other devices (ex. consoles)
* [webapp-viewer](webapp-viewer) - Application to view webapps added from the settings

<img src="screenshots/Screenshot_20261203_232437.png" width=1000px/>

### CEC and controller support

The `plasma-bigscreen-inputhandler` utility daemon handles CEC and game controller support. You can manually run it with:

```bash
PLASMA_PLATFORM=mediacenter plasma-bigscreen-inputhandler
```

For CEC support, ensure that your user has permission to access the device:

```bash
usermod -aG input $USER
```

If that doesn't work, the [udev rule](https://invent.kde.org/plasma/plasma-bigscreen/-/blob/master/inputhandler/40-uinput.rules) might not be working. Try this broader permission:

```bash
ls -l /dev/ttyACM* # Find the group the cec device belongs to

usermod -aG dialout $USER # Replace dialout with the group that the cec device belongs to
```

If CEC address detection fails, you can force the HDMI input used on the TV in
`~/.config/plasma-bigscreen-inputhandlerrc`. For example:

```ini
[CEC]
HDMIPort=2 # Default: 0 for automatic detection
```

### Test on a development machine

It is recommended to use `kde-builder` to build this from source.
See [this wiki page](https://invent.kde.org/plasma/plasma-bigscreen/-/wikis/Building-and-Testing-Locally) in order to set it up.

<details>
<summary><b>Click here to see dependencies</b></summary>

### KDE Plasma Dependencies

- [Plasma Nano](https://invent.kde.org/plasma/plasma-nano)
- [Plasma NM](https://invent.kde.org/plasma/plasma-nm)
- [Plasma PA](https://invent.kde.org/plasma/plasma-pa)
- [Milou](https://invent.kde.org/plasma/milou)
- [KScreen](https://invent.kde.org/plasma/libkscreen)
- [KWin](https://invent.kde.org/plasma/kwin)

### KDE Frameworks Dependencies

- Activities
- ActivitiesStats
- Plasma
- I18n
- [Kirigami](https://invent.kde.org/frameworks/kirigami)
- KCMUtils
- GlobalAccel
- Notifications
- PlasmaQuick
- KIO
- Wayland
- WindowSystem
- [KDE Connect](https://invent.kde.org/network/kdeconnect-kde)
- SVG

### Other dependencies

- [Bigscreen UI](https://invent.kde.org/libraries/bigscreen-ui)
- QCoro
- SDL (for game controller support)
- libcec (optional: for TV Controller support)

</details>

To start the Bigscreen homescreen in a window, you can use the following script:

```bash
#/bin/bash

# Environment variables
export QT_ENABLE_GLYPH_CACHE_WORKAROUND=1
export PLASMA_INTEGRATION_USE_PORTAL=1
export PLASMA_PLATFORM=mediacenter
export QT_FILE_SELECTORS=mediacenter
export PLASMA_DEFAULT_SHELL=org.kde.plasma.bigscreen

# Set ~/.config/plasma-bigscreen/... as location for default bigscreen configs (i.e. envmanager generated)
export XDG_CONFIG_DIRS="$HOME/.config/plasma-bigscreen:/etc/xdg:$XDG_CONFIG_DIRS"

# ensure that we have our environment settings set properly prior to the shell being loaded (otherwise there is a race condition with autostart)
QT_QPA_PLATFORM=offscreen plasma-bigscreen-envmanager --apply-settings

export PLASMA_DEFAULT_SHELL=org.kde.plasma.bigscreen
dbus-run-session kwin_wayland "plasmashell -p org.kde.plasma.bigscreen"
```

<h2 id="license">License</h2>

Plasma Bigscreen DX follows upstream Plasma Bigscreen's REUSE licensing. The
primary project license is GPL-2.0-or-later; individual files and components
may carry other licenses declared in their SPDX headers (including LGPL, MIT,
CC0-1.0, and CC-BY-SA-4.0). See [LICENSE](LICENSE), [LICENSES/](LICENSES/),
and [REUSE.toml](REUSE.toml). The bundled Breeze weather icons under
`containments/homescreen/package/contents/icons/weather/` are
LGPL-3.0-or-later (see `COPYING-ICONS` in that directory).

<br/>

<img src="https://invent.kde.org/plasma/plasma-bigscreen/-/wikis/uploads/92914bdc119ad89fb0436c1ad59e1375/image.png" width=300px>
