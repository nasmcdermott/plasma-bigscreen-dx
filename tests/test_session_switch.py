#!/usr/bin/env python3
"""Regression guard: quick settings can switch between Bigscreen and Plasma Desktop."""

from pathlib import Path
import unittest


ROOT = Path(__file__).resolve().parents[1]
MAIN_COLUMN = ROOT / "containments/homescreen/package/contents/ui/homeoverlay/MainColumn.qml"
SWAP_SCRIPT = ROOT / "bin/plasma-bigscreen-swap-session"
DESKTOP_ENTRY = ROOT / "bin/plasma-bigscreen-swap-session.desktop.cmake"
GLOBAL_CPP = ROOT / "components/bigscreenplugin/global.cpp"
GLOBAL_H = ROOT / "components/bigscreenplugin/global.h"


def qml_object_with_id(source: str, object_id: str) -> str:
    marker = f"id: {object_id}"
    marker_index = source.index(marker)
    opening = source.rfind("{", 0, marker_index)
    depth = 0
    for index in range(opening, len(source)):
        if source[index] == "{":
            depth += 1
        elif source[index] == "}":
            depth -= 1
            if depth == 0:
                return source[opening : index + 1]
    raise AssertionError(f"Unclosed QML object for {object_id}")


class SessionSwitchTest(unittest.TestCase):
    def test_quick_setting_switches_to_desktop(self) -> None:
        source = MAIN_COLUMN.read_text(encoding="utf-8")
        desktop_button = qml_object_with_id(source, "desktopButton")
        settings_button = qml_object_with_id(source, "settingsButton")
        confirm_control = qml_object_with_id(source, "confirmControl")
        cancel_button = qml_object_with_id(source, "cancelDesktopSwitchButton")
        confirm_button = qml_object_with_id(source, "confirmDesktopSwitchButton")

        self.assertIn('text: i18n("Switch to Desktop")', desktop_button)
        self.assertIn("root.requestDesktopSwitch()", desktop_button)
        self.assertNotIn("switchToDesktop()", desktop_button)
        self.assertRegex(desktop_button, r"KeyNavigation\.up:\s*keyboardButton\.upItem")
        self.assertRegex(desktop_button, r"KeyNavigation\.down:\s*settingsButton")
        self.assertRegex(settings_button, r"KeyNavigation\.up:\s*desktopButton")
        # Switching to the desktop must be confirmed first.
        self.assertIn('i18n("Switch to Desktop?")', confirm_control)
        self.assertIn("root.cancelDesktopSwitch()", cancel_button)
        self.assertIn("root.confirmDesktopSwitch()", confirm_button)
        self.assertIn("BigscreenUI.BackHandler.onActivated: root.cancelDesktopSwitch()", confirm_control)
        self.assertIn("Bigscreen.Global.switchToDesktop()", source)
        # Cancel returns to the navigable quick-settings list.
        cancel_fn = source[source.index("function cancelDesktopSwitch"):]
        cancel_fn = cancel_fn[:cancel_fn.index("}")]
        self.assertIn("desktopButton.forceActiveFocus()", cancel_fn)

    def test_swap_script_handles_both_directions(self) -> None:
        script = SWAP_SCRIPT.read_text(encoding="utf-8")

        self.assertIn("bigscreen)", script)
        self.assertIn("desktop)", script)
        self.assertIn("remove_bigscreen_config_overlay", script)
        self.assertIn("set_systemd_desktop_env", script)
        self.assertIn("set_systemd_bigscreen_env", script)
        self.assertIn("install_desktop_shortcut", script)
        self.assertIn("saved-env-boot-id", script)
        self.assertIn("saved-env-session-id", script)
        self.assertIn("saved_env_valid", script)
        # Desktop switch must restore the user's regular Plasma session
        # environment and KWin settings without Bigscreen leaking into them.
        self.assertIn("save_regular_kwinrc", script)
        self.assertIn("apply_regular_kwinrc", script)
        self.assertIn("sync_kwin_effect_from_config", script)
        self.assertIn("sync_kwin_plugin_from_config", script)
        self.assertIn("disable_virtual_keyboard_for_desktop", script)
        self.assertIn("VirtualKeyboardMode 0", script)
        self.assertIn("DESKTOP_SESSION=plasma", script)
        # Switching shells must not repurpose the normal Bigscreen power
        # button into an "Exit Bigscreen" button via launchReason=swap.
        self.assertNotIn("export PLASMA_BIGSCREEN_LAUNCH_REASON=swap", script)
        self.assertNotIn("PLASMA_BIGSCREEN_LAUNCH_REASON=$PLASMA_BIGSCREEN_LAUNCH_REASON", script)
        self.assertIn("unset-environment PLASMA_BIGSCREEN_LAUNCH_REASON", script)

    def test_desktop_entry_returns_to_bigscreen(self) -> None:
        entry = DESKTOP_ENTRY.read_text(encoding="utf-8")

        self.assertIn("Exec=plasma-bigscreen-swap-session bigscreen", entry)
        self.assertIn("Name=Switch to Plasma Bigscreen", entry)

    def test_global_exposes_desktop_switch(self) -> None:
        header = GLOBAL_H.read_text(encoding="utf-8")
        cpp = GLOBAL_CPP.read_text(encoding="utf-8")

        self.assertIn("Q_INVOKABLE void switchToDesktop();", header)
        self.assertIn("void Global::switchToDesktop()", cpp)
        self.assertIn('QStringLiteral("desktop")', cpp)


if __name__ == "__main__":
    unittest.main()
