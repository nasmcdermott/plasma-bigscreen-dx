#!/usr/bin/env python3
"""Regression guard: Cursor Navigation stays in Quick Settings without a controller."""

from pathlib import Path
import unittest


ROOT = Path(__file__).resolve().parents[1]
MAIN_COLUMN = ROOT / "containments/homescreen/package/contents/ui/homeoverlay/MainColumn.qml"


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


class CursorNavigationQuickSettingTest(unittest.TestCase):
    def test_switch_is_not_gated_on_controller_presence(self) -> None:
        source = MAIN_COLUMN.read_text(encoding="utf-8")
        cursor_switch = qml_object_with_id(source, "cursorButton")

        self.assertRegex(cursor_switch, r"\bvisible\s*:\s*true\b")
        self.assertRegex(cursor_switch, r"\benabled\s*:\s*ControllerHandler\.ControllerHandlerStatus\.serviceAvailable\b")
        self.assertNotIn("sdlControllerConnected", cursor_switch)
        self.assertNotIn("cecControllerConnected", cursor_switch)


if __name__ == "__main__":
    unittest.main()
