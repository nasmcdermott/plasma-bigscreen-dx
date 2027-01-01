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

Plasma Bigscreen is a user-friendly, open-source, Wayland desktop environment designed for devices like HTPCs and SBCs connected to TVs and projectors. It provides an intuitive experience that allows for easy navigation from a distance using remote controls. Discover an engaging environment that adapts to your preferences, offering the safety and privacy protection that come with free and open source software! DX adds a watch-next feed consumer, Fire-TV-style parental PIN controls, a weather widget, mouse control through arrows/gamepad and custom hero, logo and thumbnail art using SteamGridDB API and custom images. Applications can also declare their own artwork through the [Bigscreen App Artwork](docs/app-artwork.md) manifest or runtime D-Bus API.

<img src="lookandfeel/contents/splash/images/logo-big.svg" width=100px/>

## Install & updates

The DX session ships as an RPM on Fedora Copr. Enabling the Copr repo is a
one-time step that only registers where `dnf` looks for this package; after
that, ordinary `dnf upgrade` delivers session updates. It conflicts with
(and replaces) the stock `plasma-bigscreen` session package — installing DX
switches your TV's desktop session to this fork.

```bash
# Fedora (RPM)
sudo dnf copr enable nasmcdermott/plasma-bigscreen-dx
sudo dnf install plasma-bigscreen-dx

# Debian / Ubuntu (APT, amd64) — built from Debian sid dependencies
sudo curl -fsSL https://nasmcdermott.github.io/packages/apt/KEY.gpg \
  -o /usr/share/keyrings/nasmcdermott.gpg
echo "deb [signed-by=/usr/share/keyrings/nasmcdermott.gpg] https://nasmcdermott.github.io/packages/apt stable main" \
  | sudo tee /etc/apt/sources.list.d/nasmcdermott.list >/dev/null
sudo apt update
sudo apt install plasma-bigscreen-dx
```

RPMs are built automatically from tagged releases by
[Fedora Copr](https://copr.fedorainfracloud.org/coprs/nasmcdermott/).
Debian/Ubuntu packages are built from tagged releases in a Debian sid
container (DX needs Qt ≥ 6.11 / Plasma ≥ 6.7) and published to the
[nasmcdermott packages repository](https://github.com/nasmcdermott/packages).
The `.deb` is built locally from the tag with `packages/scripts/build-dx-deb.sh`
and committed under `packages/deb/` (the sid build is too heavy for CI
runners); CI signs and publishes the committed debs, so a new release ships
once its deb is committed there.
Installing the package switches your TV's desktop session to this fork —
it conflicts with (and replaces) the stock `plasma-bigscreen` session
package. Flatpak is not applicable: DX *is* the desktop session, not a
sandboxable app. Status: the Copr project is not publishing RPM builds yet,
so the Debian/Ubuntu route is the one that works today.

### Locations

* [components](components) - Shell components & controls libraries
* [containments](containments) - Shell components (homescreen)
* [envmanager](envmanager) - Utility that sets Plasma configuration
* [inputhandler](inputhandler) - Daemon that interprets controllers and TV remotes as keyboard input
* [kcms](kcms) - Settings modules
* [lookandfeel](lookandfeel/contents) - Plasma look-and-feel package
* [settingsapp](settingsapp) - The standalone settings application
* [shell](shell) - Plasma shell package, provides implementations for applet and containment configuration dialogs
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
