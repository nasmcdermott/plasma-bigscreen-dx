# UI Overhaul Plan — Tokamak-Grounded Cinematic UI

**Status:** Proposed — design + implementation plan, no runtime code yet. Companion interactive mockup: `docs/ui-mockup.html`; 1080p stills in `docs/mockups/previews/`.
**Scope:** `plasma-bigscreen-dx` (home screen, Settings app, system chrome,
shared `org.kde.bigscreen` components) and `plasma-bigscreen-software-center`
("Bigscreen Discover").
**Foundations:** [Tokamak Design](https://nicco.love/tokamak/design) —
materials, motion, and iconography. This plan adapts those foundations for a
remote-first TV shell rather than copying a pointer-driven desktop verbatim.

**Visual direction — "Ink & Ember" (mockup):** warm near-black ink surfaces,
ivory text, a single burnt-coral accent, editorial serif display headings
(Instrument Serif) over a modern sans UI (Instrument Sans), real photography
for media, and official app icons for Discover. Artwork is the hero; glass is
chrome only. Persistent screens stay Pastel, controls read as Wells/Glaze, and
only popups, OSDs, the Discover rail, and Veil scrims carry Frost. No neon
focus glows, broad gradient card fills, or uniform glass pills.

## 1. Scope and complete surface inventory

The overhaul covers **every user-facing surface the project owns**, not only
the headline screens. Each row below gets a Tokamak treatment and an
acceptance pass.

### 1.1 Home and launcher

| Surface | Current code | Overhaul role |
|---|---|---|
| Home stage / hero | `containments/homescreen/package/contents/ui/HomeScreen.qml`, `launcher/HomeHero.qml` | Full-bleed ambient hero driven by focus; shared hero contract; artwork/scrim rules; hero logo scale preserved |
| Home rows and cards | `launcher/LauncherHome.qml`, `DelegateListView.qml`, `launcher/delegates/*` (`AppDelegate`, `FavDelegate`, `IconDelegate`, `WatchNextDelegate`) | Glaze focus treatment, consistent card/row geometry, progress/badge/running/locked states |
| App grid and launcher switch | `launcher/LauncherGridView.qml`, `launcher/LauncherMenu.qml` | Same card/focus language; Home ↔ Grid transition direction |
| Header / clock / weather / indicators | `HomeHeader.qml`, `indicators/Clock.qml`, `indicators/Weather.qml`, `indicators/AbstractIndicator.qml` | Split into clock block, status cluster/status pill, and Quick Settings; keep every existing action reachable |
| Quick Settings | **New surface** (currently indicators jump directly to KCMs / settings) | Frost panel over a Veil; volume/well slider, connectivity, devices, battery, power, settings shortcuts |
| Search | `search/SearchWindow.qml`, `SearchTextField.qml`, `SearchListView.qml` | Frost surface over Veil; Well-styled query field; origin animation from search trigger; predictable Back to previous focus |
| Tasks / home overlay | `homeoverlay/HomeOverlayWindow.qml`, `HomeOverlaySidebar.qml`, `MainColumn.qml`, `TasksView.qml`, `TaskDelegate.qml`, `ColumnActionsRow.qml` | Frost/Pastel overlay surfaces over a Veil; maintain one-overlay rule and Back/focus restoration |
| App actions / artwork / editing | `launcher/AppOptionsDrawer.qml`, `launcher/AppImagesDialog.qml`, `FavoritesManager.qml`, `homeoverlay/WidgetBrowser.qml` | Glaze action rows/sheets, Frost overlay, Well text fields; preserve embedded-panel swap, PIN, and focus return behavior |
| Widgets | applet/widget host in `HomeScreen`/`HomeHeader`, `FavoritesManager`, `WidgetBrowser` | Preserve persistent placement model; restyle widget chrome and placement handles; do not hide widgets under new hero layers |
| Parental PIN | `launcher/PinPadOverlay.qml` | Visual skin only: Glaze keys on Frost panel over Veil; keep exact Fire-TV input model and PIN/polkit behavior |
| Pairing request | `indicators/PairWindow.qml` | Frost dialog + Veil, same accept/cancel semantics |
| App launch feedback | `launcher/StartupFeedbackWindow.qml` | New material treatment; keep cancel/Back and icon color fallback |
| OSD/toasts | app calls `Plasmoid.showOSD()` → currently `org.kde.plasmashell` `org.kde.osdService` | Design a shell-owned OSD/toast surface; keep focus-independent; prototype LayerShell overlay over fullscreen apps, retain system OSD fallback if needed |

### 1.2 System and shell chrome

| Surface | Current code | Overhaul role |
|---|---|---|
| Clock/date/weather | `indicators/Clock.qml`, `indicators/Weather.qml`, `HomeHeader.qml` | One clock component for home large/compact, idle, lock screen; preserve scale/weight/spacing/seconds/date/weather settings and tabular figures |
| Status cluster / indicators | `indicators/Search.qml`, `GridView.qml`, `Favorites.qml`, `Settings.qml`, `Volume.qml`, `Battery.qml`, `Wifi.qml`, `KdeConnect.qml`, `Shutdown.qml` | Collapse into status pill + Quick Settings; keep search/grid/settings/power discoverable; show active state in pill |
| Quick Settings | **New surface** | Central Frost/Glaze panel; replaces nine-icon row as primary quick-control surface; all existing features preserved |
| Power menu / logout | `shell/contents/logout/Logout.qml`, `LogoutButton.qml`, triggered by `indicators/Shutdown.qml` → `Global.promptLogoutGreeter("promptAll")` | Frost power sheet over Veil with Glaze action tiles; preserve all logout backend signals, countdown, other-session warning, update-pending states, `Exit Bigscreen` swap-session label |
| Lock screen / unlock | `shell/contents/lockscreen/LockScreen.qml`, `PasswordDialog.qml`, `MessageDialog.qml` | Tokamak glass/veil treatment; Well input; no hardcoded black/0.8 rectangles; keep PAM/secret flow and focus handling |
| Shell config dialogs | `shell/contents/configuration/AppletConfiguration.qml`, `ContainmentConfiguration.qml`, `ConfigurationContainmentAppearance.qml`, `WallpaperDelegate.qml` | Audit reachability; migrate/wrap in current design language; replace legacy Qt5-era drawer/KSVG styling where still shipped |
| Boot splash | `lookandfeel/contents/splash/Splash.qml` | Align logo, motion, and background tokens; no functional changes |
| Clipboard/link routing | `linkredirector/Main.qml` | Align KDE Connect device picker dialog with Frost/Glaze; keep QR/device flow |
| Camera viewer | `uvcviewer/src/CameraHomePage.qml`, `UvcViewer.qml` | Align device picker and empty state with shared controls; preserve fullscreen video |
| Web app viewer | `webapp-viewer/qml/WebApp.qml`, `WebAppView.qml` | Minimal progress/busy treatment aligned to tokens; no browser chrome added |
| Wallpaper / desktop fallback | `shell/contents/configuration/*`, desktop settings entry in `ConfigWindowSidebar` | Keep the desktop fallback dialog and triggers; restyle confirmation surfaces |

### 1.3 Settings app and KCMs

| Surface | Current code | Overhaul role |
|---|---|---|
| Settings shell | `settingsapp/qml/Main.qml`, `ConfigWindowSidebar.qml`, `KCMContainer.qml`, `SidebarDelegate.qml` | Pastel shell + grouped navigation + Settings home/search; Frost transient child sidebars |
| Settings registry/model | `settingsapp/kcmslistmodel.cpp`, `modulesmodel.cpp` | Group/order/icon/status registry, keyword search, last-used/default landing state |
| KCM pages | `kcms/audio-device-chooser`, `bigscreen-settings`, `display`, `input`, `kdeconnect`, `security`, `wallpaper`, `webapps`, `wifi` | Grouped Wells/cards, Glaze rows/controls, live previews; migrate high-traffic pages first |
| Child sidebars | `AudioDelegateSidebar`, `ColorSchemeSidebar`, `DeviceTimeSettingsSidebar`, `ShortcutsPickerSidebar`, `GameControllerSidebar`, `DeviceConnectionSidebar` (KDE Connect/Wi-Fi), `WebAppInfoSidebar` | Frost sheets over Veil; preserve single-overlay swap and focus return |
| Dialogs/pickers | `display/ConfirmDialog.qml`, `ScaleDialog.qml`, `wifi/PasswordDialog.qml`, `DatePicker.qml`, `TimePicker.qml`, `PairRequest.qml`, web-app add/edit/delete, KDE Connect plugin config | Frost dialog + Well field style; keep all existing button semantics and Back paths |

### 1.4 Bigscreen Discover (`plasma-bigscreen-software-center`)

| Surface | Current code | Overhaul role |
|---|---|---|
| Shell/navigation | `src/qml/AppShell.qml`, `NavigationRail.qml`, `Main.qml` | Floating Frost rail + Pastel content; grouped sections; origin/direction motion |
| Home | `pages/HomePage.qml`, `FeaturedBanner.qml`, `CardRow.qml`, `AppCard.qml` | Cinematic featured stage + editorial shelves; official app icons and real artwork in the Ink & Ember direction |
| Discover / Categories | `pages/DiscoverPage.qml`, `CategoriesPage.qml`, `AppGridView.qml`, `SortBar.qml` | Unified browse/search surface, responsive larger cards, filter/sort sheets, category entry points |
| Detail | `pages/AppDetailPage.qml` | Full-bleed hero/screenshot stage + Frost metadata/action panel; preserve transactions and progress |
| Updates / Installed / Sources / Community | `pages/UpdatesPage.qml`, `InstalledPage.qml`, `SourcesPage.qml`, `NewStuffPage.qml`, `SectionListView.qml`, `ListRow.qml`, `SectionState.qml` | Consistent shell, grouped state, progress/empty/error states in shared components |
| Settings / dialogs | `pages/SettingsPage.qml`, `components/ShellDialog.qml`, `SectionHeader.qml` | Shared settings rows; glass quality/reduce motion/scale persistence; Frost dialogs |

### 1.5 Shared components

- `components/bigscreenplugin/qml/` (`org.kde.bigscreen`): current
  `Button`, `ButtonDelegate`, `ItemDelegate`, `SwitchDelegate`, `Dialog`,
  `SidebarOverlay`, `DelegateBackground`, `PopupBackground`, etc. Keep their
  public API and add the Tokamak material components alongside them.
- `components/bigscreenplugin/qml/controls/Units.qml`: existing typography
  and sizing units; new tokens extend rather than fork them.
- `bigscreen-ui` (separate repo): BackHandler/EnterKeyHandler/key navigation
  helpers; only touch if a new surface needs helper changes.

## 2. Tokamak foundations

Source: <https://nicco.love/tokamak/design>. The site defines four materials
plus wells, a spring/fade motion system, and iconography rules. This plan uses
those foundations directly and adapts pointer-specific behavior for remote/D-pad
first use.

### 2.1 Materials and where Bigscreen uses them

| Tokamak material | Definition | Bigscreen application | Cost / fallback |
|---|---|---|---|
| **Pastel** | Fully opaque persistent surface, slightly tinted with the wallpaper accent; maximum contrast/readability; non-interactive background for window content and sidebars | Settings content/sidebar background, Discover content surfaces, persistent list panes, home overlay's persistent side panel where it does not need to reveal the app underneath | No blur; tinted from `Kirigami.Theme` / wallpaper accent. Always works with reduced transparency |
| **Wells** | One step deeper than Pastel: grouped cards, fields, slider tracks; hairline + soft inner shadow | Settings groups/cards, search/text fields, PIN/input fields, volume and brightness slider tracks, choice cards, progress tracks, list group containers | No blur; opaque/near-opaque well fill + hairline + inner shadow. Works in all quality modes |
| **Frost** | Surfaces that come and go, are interactive, or cover content: popups, menus, tooltips, dialogs, notifications, OSDs, plus panels/headers/status bars around content. Strong blur + saturation/brightness/contrast boost + ~90% opaque tint | Top nav/header chrome, status pill, Quick Settings panel, power menu, Search overlay, all dialogs/sheets, child sidebars, OSD/toasts, lock-screen password card, Discover floating rail/featured overlays | Strong blur of shared backdrop; 90% tint means opacity fallback remains legible. Never put Frost on every card |
| **Glaze** | Directly interactive elements: buttons, items, menu items, tabs, toggles, switches, radios, checkboxes; lit as the pointer approaches; focus/active/hover states; toggleable vs action colors | Card focus/hover, rail items, settings rows and switches, quick tiles, power actions, nav items, slider thumbs, PIN keys, Discover cards/actions | Lightweight: fill/border/shadow/focus animation; no blur. Pointer proximity becomes focus lighting on D-pad |
| **Veil** | Transparent helper surface that gently blurs/desaturates what is underneath to focus the active element, stronger nearer the highlighted thing; covers the full window when a dialog blocks input | Behind Quick Settings, power menu, Search, sheets, app options drawer, pairing request, PIN pad, blocking dialogs, lock-screen prompt; reinforces focused card/panel | Uses same shared backdrop capture or KWin blur; opaque scrim fallback at Off/Balanced quality |

Hard rules from the Tokamak model:

- **Glass is Frost, not every surface.** Persistent content stays Pastel;
  input groups sit in Wells; transient/chrome surfaces use Frost; focus/active
  hit targets use Glaze; focus isolation uses Veil. This prevents washed-out
  artwork, unreadable text, and per-card blur cost.
- **Photos/artwork are content, not material.** Hero art, app icons, posters,
  and screenshots keep their own colors; scrims/Veil provide separation where
  text or chrome sits over them.
- **Frost is 90% tinted**, not near-transparent; blur plus
  saturation/brightness/contrast boost carries the glass feel. Do not use
  30–50% alpha glass text panels.
- **Light/dark**: Pastel tint derives from the color scheme/wallpaper accent;
  Frost/Glaze/Veil use theme-aware colors. Remove hard-coded white RGBA in
  shared and Discover components.
- **TV adaptation**: Tokamak's Glaze and Veil assume a pointer. On D-pad,
  focus is the light source: the focused item gets the Glaze lit state, and
  neighbor items respond to focus proximity where motion supports it. Where a
  real pointer/cursor is active (mouse, gamepad cursor, KDE Connect remote),
  pointer proximity may be used too, but no information may exist only on
  hover.

### 2.2 Motion foundations

Implement a `Motion` singleton and reusable behaviors; do not hand-tune
durations per component.

- **Springs for movement and size; fades only for color/opacity.** Any move
  or resize uses a critically damped spring (no overshoot or bounce). Spring
  duration follows travel distance (until 99% of distance is covered), not
  component type. Retargeting mid-animation continues from current position
  and velocity.
- **Fades** transition color, border, and shadow together (hover/focus/press),
  and opacity-only changes in place.
- **Arcs**: when moving/growing on both axes, one axis leads. Vertical leads
  by default (60% of duration); if originating from the left/right screen
  edge, horizontal leads. On the return path the leading axis swaps so the
  motion retraces the same arc. Applies to panels/dialogs, maximize/restore,
  and rail/card transitions.
- **Origin**: a surface opened from an element grows out of that element
  (Quick Settings from status pill, power menu from power tile, dialog from
  its invoking row, search from search trigger, options drawer from card).
  Start as a small copy as wide as the origin, become fully opaque halfway,
  and split the remaining shape difference 50% content squeeze / 50% crop on
  the side away from origin. No origin → fade in place.
- **Direction**: replacing views moves in navigation direction — deeper
  enters from right, Back enters from left, both travel 72px; old view fades
  out during the first two-thirds, new view fades in during the last
  two-thirds. Shared elements stay still; changing headers/buttons only fade.
  Use for Settings drill-down, Discover detail, KCM sidebars, multi-page
  popups.
- **Making room**: reorder (favorite move, widget placement, list/grid item
  reorder) lifts the item above a Pastel surface with hairline + soft shadow
  while others shift. Leaving items fade and shrink to 94%; the gap closes
  90ms later. Use in Edit Home Screen, app grid, settings lists.
- **Gestures** (touch/pointer): content follows input directly; release
  continues with a spring at release velocity, completing past 25% or on a
  fast-enough flick; otherwise return. D-pad must have equivalent button
  paths for every gesture-driven action.
- **Animation speed setting**: scale durations/springs by the user's
  animation-speed preference and provide an explicit Bigscreen "Reduce
  motion" which replaces movement with fades. Respect release/retarget
  behavior whether running at normal or reduced speed.

### 2.3 Iconography foundations

- **Symbolic icons**: 1px lines at every size on the pixel grid with round
  ends; circles 1px larger than the drawing size. Follow Tokamak's
  drawing/margin/corner table when authoring or fixing icons (e.g. 22px icon
  → 16px drawing, 3px margin, 1.5px corner radius). At TV sizes (32/48px and
  up), preserve the same drawing rules rather than scaling up desktop icons
  blindly.
- **Symbolic color**: object in text color at 10% fill; action in accent
  color; positive/neutral/negative state and destructive actions at 25%
  fill. One badge per icon, bottom-right. "Off" is a 1px diagonal slash with
  1px gaps. Level icons show the missing part at 40% opacity.
- **Colorful icons**: app/place/trash/desktop icons follow the Tokamak size
  and drawing rules: apps 40×40 in a 48px box with 4px margin, places 3/4
  height with 1/8 above/below, folder/shape radii and light/edge/symbol
  rules per the design reference. Use Breeze icons where they comply and
  fill gaps with a small project-owned set in `org.kde.bigscreen`.
- **Audit**: inventory every `icon.name` used in home, quick settings, power,
  lock, settings, and Discover; replace mismatched/legacy sizes and ensure
  status icons (Wi-Fi levels, battery, volume, controller/remote) use the
  Tokamak level/off/badge convention. Wire icons through one shared
  wrapper/helper so size/color/disabled states are consistent.

## 3. Shared implementation in `org.kde.bigscreen`

Add to `components/bigscreenplugin/qml/` (exported as `org.kde.bigscreen`),
keeping existing controls compatible.

### 3.1 Tokens and primitives

- `TokamakTokens.qml` (singleton): Pastel/Frost/Well/Glaze/Veil colors and
  opacities derived from theme + wallpaper accent; blur/saturation/contrast
  strengths; radii, spacing, type scale, focus widths, icon sizes; quality
  levels. Extend `Units.qml`, do not fork it.
- `Motion.qml` (singleton): named critically damped spring configs
  (focus, panel, page, ambient), distance mapping, fade configs, animation
  speed factor, reduce-motion switch.
- `PastelSurface.qml`: opaque theme-tinted persistent background.
- `Well.qml`: inset nested surface with hairline + soft inner shadow;
  reusable for groups, fields, slider tracks.
- `FrostSurface.qml` / `FrostBar.qml` / `FrostSheet.qml`: shared glass
  material (blur sample + saturation/brightness/contrast + 90% tint + rim +
  shadow). One shared blur source; do not allocate one per instance.
- `Veil.qml`: transparent blur/desaturate scrim with strength falloff toward
  the active target; full-window mode for blocking modal surfaces.
- `GlazeSurface.qml` / `FocusFrame.qml`: interactive fill/border/hover/focus
  state, scale lift, lit edge/glow, pressed and toggled colors; used by
  cards, rows, nav items, and buttons.
- `AmbientBackdrop.qml`: backdrop image crossfade + scrims + single
  downscaled blurred texture shared by Frost/Veil.
- `HeroStage.qml`: shared full-bleed hero contract for Home and Discover
  (backdrop, logo/title, metadata, actions, scrim).
- `BigscreenClock.qml`: large/compact/idle/lock presentation with shared
  configuration and tabular figures.
- `StatusPill.qml`, `QuickSettingsPanel.qml`, `PowerMenu.qml`,
  `OsdSurface.qml`: system chrome built from the primitives above.
- Settings primitives: `SettingsScaffold`, `SettingsSection`, `SettingsRow`,
  `SettingsChoice`, `SettingsStepper`, `SettingsPreview`.
- `BigscreenIcon.qml`/icon helper: Tokamak sizing, symbolic coloring, badge
  and disabled/off conventions.

### 3.2 Blur architecture for Frost and Veil

Qt Quick cannot blur arbitrary content behind an item with one call; split
by scene:

1. **In-scene glass** (Home, Settings, Discover, overlays inside one
   fullscreen window): capture the current backdrop/wallpaper once at reduced
   resolution (quarter-res baseline), blur it once, and sample that texture
   in Frost/Veil surfaces while adding tint/color boost. Re-blur only on
   hero/wallpaper changes. Never per card/row.
2. **Overlays over other apps** (home overlay sidebar/tasks, shell OSD,
   dialogs that must sit over a running app, Settings launched over Home):
   prototype compositor blur-behind with `KWindowEffects::enableBlurBehind`
   + `enableBackgroundContrast`, verifying it on the actual LayerShell
   window. If unsupported, use the scrim/opaque fallback from tokens. Do not
   make the compositor effect a correctness dependency.
3. **No per-item FBOs**: avoid broad `layer.enabled`; use `MultiEffect` only
   for shadows/glows; no new `Qt5Compat.GraphicalEffects` imports (replace
   old ones as surfaces are migrated).
4. **Quality tiers**: High = full Frost blur/color boost + Veil; Balanced =
   lower-res/simpler blur, same tint hierarchy; Off/reduce-transparency =
   Pastel/Well/Glaze with tinted Frost/Veil substitutions. Frost's ~90% tint
   keeps contrast valid in every tier.

### 3.3 Compatibility

- Keep existing control APIs (`ButtonDelegate`, `SwitchDelegate`, etc.)
  intact; new components are additive.
- Bigscreen Discover retains its compatibility path (`AppShellLegacy.qml` /
  module probe) so it can launch against an older `org.kde.bigscreen`; new
  imports use feature detection, and fallback renders flat Pastel/theme
  surfaces.
- Existing `org.kde.bigscreen.ui` BackHandler/EnterKeyHandler contracts stay
  unchanged.

## 4. System chrome and overlays

### 4.1 Clock, date, weather, status

- `BigscreenClock` serves **home large**, **home compact row**, **idle**,
  **lock screen**; preserves `clockScale`, `clockWeight`,
  `clockLetterSpacing`, `clockShowSeconds`, `clockShowDate`, time/date
  locale logic, and tabular figures.
- Home header layout: clock/date/weather left; Search + app grid/home switch
  + status pill (and direct power if kept) right. In large state the clock
  sits with hero/art scrims; in compact state it springs/fades smoothly.
- Status pill shows live summary states (Wi-Fi, volume, battery,
  KDE Connect/controller) from existing models; active/alert state uses
  Glaze accent/semantic rules, not raw color.

### 4.2 Quick Settings (new surface)

A Frost panel (Veil behind, origin from status pill/top-right) that becomes
the primary quick-control surface while preserving every existing indicator
action:

- **Volume/audio**: Well slider + mute, current output; opens full audio
  settings/device picker. Uses existing PulseAudio/PreferredDevice models.
- **Wi-Fi**: current network/state, opens Wi-Fi KCM or network sheet; no
  duplicate NetworkManager logic.
- **KDE Connect**: connected/pairing status, opens device KCM/actions.
- **Battery/controller/remote**: status rows from existing models.
- **Display/brightness**: only if a real backend already exists or is added
  behind a verified service; otherwise omit rather than show dead controls.
- **Shortcuts**: Settings, Edit Home Screen, Search (if not top-level),
  app grid; all current nine-indicator actions must be reachable in at most
  one extra press.
- **Power**: selecting Power swaps the panel's content in place to the
  power menu (one overlay, Back returns to Quick Settings or Home per origin
  rules); no second stacked overlay.
- Focus: opens on the most useful/remembered control, arrows move
  spatially (sliders adjust with Left/Right when focused), Back closes to
  the previously focused trigger, volume/slider values are spoken/labelled
  for accessibility.

### 4.3 Power menu and logout

- Replace the opaque black `Logout.qml` look with a Frost panel over a Veil
  (lock screen/homescreen/app context visible beneath, slightly blurred and
  desaturated). Keep `Logout.qml`'s signals and countdown state machine
  intact.
- Actions: Lock (where available), Log out, Sleep, Restart, Shut down, and
  `Exit Bigscreen` when `launchReason === "swap"` (never mislabel it as
  Shut down). Show update-pending wording, auto-trigger countdown, Escape/
  Back cancel, and the other-users-logged-in warning in a Well warning card.
- Action tiles use Glaze states + Tokamak symbolic icons; destructive
  actions use negative state color at the specified fill. Default focus is
  safe and predictable; focus returns to navigable home/overlay after cancel.
- Trigger origin: power button/status pill; panel grows from origin, Back
  returns there. If invoked full-screen by the session greeter, it opens as
  a centered/full-screen Veil with a Frost card (no origin) and fades in
  place.

### 4.4 Lock screen

- `LockScreen.qml`: big lock-screen clock (shared `BigscreenClock`), Frost
  password card, Well text field, Glaze unlock button, Veil over the
  wallpaper; `MessageDialog` becomes a Frost/Well message. Keep
  WallpaperFader, PAM secret flow, error/info message bindings, and the
  "any key opens password dialog" behavior.
- No hard-coded opaque black or 0.8 rectangles; use shared tokens and
  theme-aware colors.

### 4.5 OSD/toasts and notifications

- Currently `Plasmoid.showOSD()` sends `showText` to the Plasma
  `org.kde.osdService`; this is a system service outside the project. Plan a
  shell-owned `OsdSurface` (Frost toast, Glaze/semantic icon, optional
  value/progress bar for volume/brightness) shown focus-independently, with
  the same Tokamak material/motion.
- Prototype as a LayerShell overlay owned by the shell if it must appear
  over fullscreen apps; if that cannot overlay reliably, keep the existing
  system OSD as the fallback and only use the custom surface for in-shell
  toasts. Do not block input or steal focus.
- Live Plasma notifications are also system-owned and not currently wrapped
  by this repo. Audit what actually appears in the Bigscreen session; if
  desktop-styled notifications show up, decide whether to add a Bigscreen
  notification presenter/quick-panel history slot or leave it out of scope.
  Do not imply notification-center functionality that no backend provides.

### 4.6 Search, tasks, and overlay surfaces

- **Search**: Frost full-height surface over Veil, Well query field,
  Glaze result rows; origin from search icon; Back closes and restores the
  exact previous focus item; OSK behavior unchanged.
- **Tasks/home overlay**: Frost sidebar/task list over Veil (blur/desaturate
  the app/home beneath where KWin or shared backdrop supports it); keep
  `openTasks`, close-all, screenshot, desktop switch, and focus transitions.
- **App options drawer / images panel**: one Frost sheet over Veil; actions
  are Glaze rows; embedded customize panel slides in directionally (deeper
  from right, Back from left) with 72px/fade rule; Back always returns to
  the actions list before closing.
- **PIN pad**: Frost panel over Veil; Glaze keys; no focus navigation inside
  pad; exact Fire-TV directional digit entry and Back-delete behavior stay.
- **Pairing request**: Frost dialog over Veil; accept/cancel focus kept.
- **Startup feedback**: ambient/pastel stage with Glaze icon shadow and
  reduced-motion-friendly fade; keep timeout/cancel semantics.
- **Favorites manager, widget browser, placement handles**: Pastel/Frost
  overlay, Well lists, Glaze controls; preserve widget placement bounds and
  focus restore; use "making room" motion for reorder/remove.

## 5. Settings redesign

### 5.1 Target model

A TV settings hub built on Pastel + Wells + Frost child sheets, not a raw
alphabetical KCM directory:

```
┌────────────────────────── Settings ─────────────────────────────┐
│  [Search settings…]                                             │
│                                                                 │
│  Picture & Sound      Network & Devices    Remotes & Input      │
│  Display  Wallpaper   Wi-Fi  KDE Connect   Controllers / CEC    │
│  Audio  Appearance    …                                          │
│                                                                 │
│  Apps & Family        System                                     │
│  Web Apps  Parental   Time & Language  Desktop Settings         │
└─────────────────────────────────────────────────────────────────┘
```

Inside a section: grouped category navigation + content pane. Persistent
shell is Pastel (accent-tinted), groups are Wells, controls are Glaze, child
sidebars/pickers are Frost over Veil. Existing `KCMContainer` lifecycle stays;
the visual and navigation shell changes around it.

### 5.2 Navigation, search, and IA

- Replace alphabetical `KcmsListModel` ordering with an explicit registry:
  KCM id → group, order, icon, title, optional status text. Today
  `settingsapp/kcmslistmodel.cpp` sorts alphabetically and `Main.qml` opens
  KCM index 0; launch the Settings home or last-used module instead.
- Groups: **Picture & Sound** (Display, Wallpaper, Audio,
  System/Appearance), **Network & Devices** (Wi-Fi, KDE Connect), **Remote &
  Input** (Input), **Apps & Family** (Web Apps, Security), **System**
  (Desktop Settings fallback, about/reset where available).
- Search over KCM names, descriptions, and `X-KDE-Keywords` (`ModulesModel`
  already extracts keywords; `KcmsListModel` does not). Search uses the OSK
  and restores focus on close.
- Glanceable status on Settings home: current Wi-Fi network, connected
  controller count, PIN/lock state, clock/theme summary.

### 5.3 Controls and KCM pages

- Standard row: title, short description, current value on the right,
  chevron or Glaze toggle/switch; one focusable row per setting; no nested
  focus traps.
- Replace modal combo boxes for scalar choices with inline segmented
  controls or a compact Frost choice sheet; keyboard/remote path for every
  choice. First candidates: clock size, clock weight, clock spacing,
  interface scale.
- Live preview Well/card at the top of Appearance/System and Display: mini
  home/clock preview, display layout preview, audio device preview.
- Priority pages:
  - **System / Appearance**: split Homescreen appearance, Clock, System;
    live preview of tiles, blur/transparency quality, color scheme, clock
    scale/weight/spacing.
  - **Display**: visual arrangement/resolution cards, large confirm/scale
    dialogs as Frost sheets.
  - **Audio**: output/input device cards, Well sliders, current default.
  - **Wi-Fi / KDE Connect**: network/device cards with state and connected
    actions; pairing stays single-modal.
  - **Input / Security / Web Apps / Wallpaper**: consistent shell/rows;
    preserve PIN pad conventions, polkit flow, and web-app add/edit/delete
    semantics.
- Remove legacy hard-coded rectangle backgrounds in KCM child sidebars and
  dialogs; route them through shared Frost/Well/Focus components.

## 6. Bigscreen Discover redesign

Discover keeps its real catalog, provider-neutral identities,
identity-anchored focus, virtualized grids, and tests. This is a material
and interaction overhaul.

- **Shell**: floating Frost navigation rail with Tokamak symbolic icons,
  grouped sections (Browse, Library, System), clear Glaze current-section
  marker, Pastel content surface (accent-tinted) so content stays readable
  while chrome carries Frost. Keep focus graph/Back policy; section
  consolidation (e.g. Categories into Browse) only after tests are updated.
- **Home**: apply the Ink & Ember direction: build a proper featured stage
  with full-bleed app art/screenshot composition, app icon cluster, logo/
  title/summary, Frost metadata/action overlay, and an asymmetric editorial
  title block; use real official app icons and editorial 16:9 Glaze cards
  in larger rails. Real data only (featured JSON, ODRS, deterministic
  catalog fallback); no invented popularity labels. "TV Certified" is a
  curated shelf/filter from existing data.
- **Discover / Categories**: search, category filtering, and results read as
  one surface; search field is a Well; filters/sort open Frost sheets; grid
  uses responsive larger Glaze cards and focus lift. Snap results stay
  merged in the same grid/identity flow.
- **Cards/detail**: larger artwork/app icon, readable title, two-line
  summary, source/status badge; focus ring + elevation. Detail has full-bleed
  hero/screenshots, Frost metadata panel, clear primary action (Install /
  Open / Update / Remove), secondary actions, description, reviews, source
  artifacts; preserve transaction state/progress.
- **Updates / Installed / Sources / Community**: same shell, grouped state,
  progress/empty/error states on Pastel/Well surfaces; Community stays
  allowlisted KNewStuff.
- **Settings**: shared Settings components; interface scale plus
  glass/transparency quality, reduce motion, artwork cache; persist via
  `UISettings`.
- **Artwork fallback**: local AppStream/cached screenshot/icon when
  available, else deterministic gradient/icon composition; never block the
  grid on network artwork.

## 7. Home screen redesign

Target composition:

```
┌─────────────────────────────────────────────────────────────────┐
│  clock/date/weather              search  apps  [status pill]    │
│                                                                 │
│  full-bleed ambient hero (focused item or idle spotlight)       │
│  [ logo ]                                                       │
│  title · metadata · progress                                    │
│  [ Open ]  [ Details ]                                          │
│                                                                 │
│  Continue Watching / Favorites / Recent / Applications / Games  │
│  [ large Glaze cards, focus lift, scroll peek ]                  │
└─────────────────────────────────────────────────────────────────┘
```

- **Focus is the star**: focused card drives backdrop, logo, title,
  metadata, and actions through the existing `heroData` interface. Preserve
  the unified hero-logo scale rule (SGDB/media logo measured from the live
  Nuvio rule, 1.1× → 27.5% width budget, 11 gridUnits cap, no fixed-height
  app branch) and the 3-line summary under subtitle. Move presentation into
  `HeroStage`/`AmbientBackdrop`; keep app-manifest/SGDB artwork resolution in
  `HomeHero`.
- **Top navigation**: compact Frost/Glaze nav (`Home`, `Apps`, `Games`,
  `Discover`, Search, status/quick) replaces the permanent nine-icon
  indicator row. Secondary indicators move into Quick Settings so every
  function remains one remote press away. Discover launches Bigscreen
  Discover rather than embedding it. Keep clock/date/weather visible and
  legible.
- **Rows**: keep `Continue Watching`, `Next Up for you`, `Favorites`,
  `Recent`, `Applications`, `Games` and their settings toggles. Restyle
  through shared `FocusFrame`/Glaze card surfaces: 16:9 media cards,
  consistent app tiles, progress bars, source/kind badges, running/locked
  indicators, scroll peek. Keep `DelegateListView` ordering/key handling;
  restyle delegates and row spacing in one place. Use "making room" for
  reorder and list removal.
- **View transitions**: Home ↔ App Grid and grid-row moves use direction/
  spring/fade rules; hero backdrop changes use slow crossfade; focus
  movement uses critically damped springs with no overshoot.
- **Idle / ambient mode** (separate phase): after quiet timeout fade chrome
  and show calm clock/weather + ambient hero; any remote input restores
  focus to the previous item. Coordinate with power management; respect
  reduce motion and never fight the lock screen.
- **Overlays**: Home overlay/tasks, app options/images, PIN, pairing,
  search, startup feedback, OSD, and dialogs all use Sections 2–4
  materials/motion and existing one-modal/Back rules.
- **Widgets**: preserve persistent widget placement host, stored positions,
  WidgetBrowser, and placement handles; restyle widget chrome and editing
  surfaces without changing placement input model or hiding widgets under
  the hero/top nav. Keep widget z-order correct against hero-scrim layers.

Key files: `HomeScreen.qml`, `HomeHeader.qml`,
`launcher/LauncherHome.qml`, `launcher/HomeHero.qml`,
`launcher/LauncherMenu.qml`, `launcher/LauncherGridView.qml`,
`launcher/DelegateListView.qml`, `launcher/delegates/*`,
`homeoverlay/*`, `indicators/*`, `search/*`, `launcher/AppOptionsDrawer.qml`,
`launcher/AppImagesDialog.qml`, `FavoritesManager.qml`,
`launcher/PinPadOverlay.qml`, `launcher/StartupFeedbackWindow.qml`, and
`main.qml`. Prefer extracting new visual components instead of growing these
files further.

## 8. Auxiliary and app-level surfaces

- **Shell configuration**: audit `AppletConfiguration.qml` /
  `ContainmentConfiguration.qml` reachability; their imports are legacy
  Qt 5-era (`QtQuick 2.6`, `QtQuick.Controls 2.3`, `KSVG.FrameSvgItem`).
  If still reachable, migrate or wrap wallpaper/widget configuration in
  current Tokamak components; otherwise verify no route exposes them and
  document that. Keep `WallpaperDelegate` focus and apply behavior.
- **Desktop settings fallback**: keep `ConfigWindowSidebar`'s desktop switch
  confirmation and `Switch to Desktop` wording; convert its Bigscreen.Dialog
  to shared Frost/Glaze styling.
- **Link redirector**: `linkredirector/Main.qml` device picker/states use
  shared Frost/Dialog, Glaze rows, Well separator, and Tokamak icons; keep
  KDE Connect pairing and QR behavior.
- **UVC viewer**: `CameraHomePage.qml` select-device list uses shared
  Glaze rows + Well/Pastel surface; empty state uses shared placeholder
  tokens; preserve fullscreen video behavior.
- **Web app viewer**: align loading progress/busy treatment and window
  background/tokens; keep fullscreen web app behavior.
- **Boot splash**: align logo, background, and intro easing with motion
  tokens/reduce-motion; keep stage timing from Plasma.
- **Notifications**: system-owned; only bring in scope if live-session audit
  shows desktop-styled notifications (see §4.5).

External app UIs (e.g. Nuvio) are out of scope; only project-owned surfaces
are restyled.

## 9. Delivery order

| Phase | Deliverable | Exit gate |
|---|---|---|
| 0. Tokamak foundation | Tokens (Pastel/Well/Frost/Glaze/Veil), `Motion` singleton, icon helper + icon audit, `FocusFrame`, `AmbientBackdrop`, `HeroStage`, preview/motion harness at 1080p & 4K | Primitives render in standalone preview; motion gallery demonstrates spring/fade/origin/direction/making-room; blur benchmarked; no shell behavior changed |
| 1. Settings | Settings home/grouped registry/search, shared settings rows, KCM migration (Appearance/System, Display, Audio first), child sidebars/dialogs | Full focus/Back/OSK/PIN walkthrough; KCM save/load behavior unchanged; live shell restart batched |
| 2. Bigscreen Discover | Glass rail/shell, cinematic Home, cards/grid, detail hero, shared settings page | Full `ctest` green; navigation/layout tests extended; screenshot sweep 1080p/4K; catalog/focus contracts unchanged |
| 3. Home + system chrome | Hero stage, top nav, clock/status pill, Quick Settings, power menu, lock screen, OSD, rows/delegates | Injected-input walkthrough every surface incl. Back from every state; all prior indicator actions reachable; Watch Next/Favorites/Recent/widgets/PIN/Search neighbor check; stable frame pacing |
| 4. Remaining shell surfaces | Home tasks overlay, app options/images, favorites/widget browser, placement handles, pairing, startup feedback, search polish, widget/desktop config, splash, auxiliary app alignment | Every listed §1 surface audited and styled or explicitly marked system-owned; no leftover legacy rectangles/colors in touched surfaces |
| 5. Polish | Light/dark, reduce transparency/motion, animation-speed setting, perf cleanup, docs/screenshots | Build/qmllint/type-check/clean-load checklist; no hard-coded glass colors; known limitations documented |

Order rationale: Settings is the smallest standalone surface to prove the
materials; Discover validates the shared kit in a second app; Home + system
chrome has the largest regression surface and goes last so it reuses proven
components. If preferred, Home can move earlier after Phase 0 — but quick
settings/power/lock/OSD must be implemented in the same phase as the header
refactor so no indicator action is temporarily lost.

## 10. Risks and guardrails

- **Tokamak is pointer-first; Bigscreen is remote-first**: never depend on
  hover or pointer proximity for information/actions. Glaze focus states,
  keyboard paths, and Back exits come first; pointer lighting is additive.
- **Blur cost at 4K**: one downscaled shared blur, cached; Frost ~90% tint
  and Veil fallbacks keep visuals intact at lower quality. Never per-card
  blur. Measure before/after on the Arc A770 and keep Balanced/Off.
- **Readability**: 90% Frost tint, Pastel/Well contrast, directional scrims,
  theme-derived text colors; test light/dark and bright artwork. Couch
  minimum type sizes.
- **Focus/one-modal regressions**: preserve focus graphs and Back semantics;
  add tests before restyling where missing; verify with injected input, not
  code reading. Quick Settings ↔ power content swap must remain one overlay.
- **Motion interruption**: springs must be interruptible from current
  position/velocity; never queue stale animations; respect reduce-motion and
  user animation speed. Do not add overshoot/bounce.
- **Cross-repo compatibility**: Discover must still start against an older
  `org.kde.bigscreen`; additive APIs, feature detection, flat fallback.
- **System-owned surfaces**: OSD/notifications/power/lock have services
  outside the repo; prototype KWin blur-behind/LayerShell OSD before
  committing, keep working fallbacks, and don't break session/polkit/PAM
  flows for visuals.
- **Scope creep**: catalog/backend behavior out of scope except surfacing
  existing data; no fake Discover data; no source favoritism changes.
- **Live session**: batch shell restarts, check Nuvio playback before
  restarting, follow repo self-check checklist per code phase.

## 11. Decisions to confirm before implementation

1. Confirm the Tokamak mapping: **Pastel** for persistent content,
   **Wells** for groups/fields, **Frost** for chrome/overlays, **Glaze** for
   controls/focus, **Veil** for focus isolation. Is that the intended meaning
   of "liquid glass" here, or do you want persistent Settings/Discover
   backgrounds to remain more translucent than Pastel?
2. Confirm replacing the nine-icon header row with **clock/weather left +
   Search/App switch/Status pill right**, with all older indicator actions
   inside Quick Settings (and power either direct or one press inside).
3. Confirm the Quick Settings contents and whether the Power menu lives
   inside Quick Settings (recommended, one overlay) or stays a separate
   full-screen destination.
4. Should OSD/toasts become project-owned (with LayerShell prototype and
   fallback), or stay on the Plasma system OSD?
5. "Discover apps" scope = Bigscreen Discover plus app browsing in Home, or
   Bigscreen Discover only?
6. Keep all eight Discover sections initially, or fold Categories into
   Browse once tests are updated?
7. Minimum GPU target: should High glass default on Arc A770 only, with
   Balanced default on integrated GPUs? Confirm whether live Plasma
   notifications need to be included.
