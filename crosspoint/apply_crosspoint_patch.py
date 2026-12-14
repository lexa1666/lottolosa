#!/usr/bin/env python3
"""Apply the Lottolosa downstream integration to a clean CrossPoint checkout."""
from pathlib import Path
import shutil

ROOT = Path(__file__).resolve().parents[1]
CP = ROOT.parent / "crosspoint-src"
if not CP.exists():
    raise SystemExit("Expected CrossPoint checkout at ./crosspoint-src")

def replace_once(path, old, new):
    p = CP / path
    data = p.read_text(encoding="utf-8")
    if new in data:
        return
    if old not in data:
        raise SystemExit(f"Patch context not found in {path}: {old[:90]!r}")
    p.write_text(data.replace(old, new, 1), encoding="utf-8")

dest = CP / "src/activities/lottolosa"
dest.mkdir(parents=True, exist_ok=True)
for name in ("LottolosaActivity.h", "LottolosaActivity.cpp", "lottolosa_core.h", "lottolosa_core.cpp"):
    shutil.copy2(ROOT / "crosspoint" / name, dest / name)

replace_once(
    "src/activities/ActivityManager.h",
    "enum class HomeMenuItem { NONE, FILE_BROWSER, LIBRARY, PLUGINS, OPDS_BROWSER, FILE_TRANSFER, SETTINGS_MENU };",
    "enum class HomeMenuItem { NONE, FILE_BROWSER, LIBRARY, PLUGINS, OPDS_BROWSER, FILE_TRANSFER, SETTINGS_MENU, LOTTOLOSA };"
)

replace_once(
    "src/activities/home/HomeActivity.h",
    "    if (item == HomeMenuItem::SETTINGS_MENU) return i;\n    return 0;",
    "    if (item == HomeMenuItem::SETTINGS_MENU) return i;\n    if (item == HomeMenuItem::LOTTOLOSA) return i + 1;\n    return 0;"
)
replace_once(
    "src/activities/home/HomeActivity.h",
    "    if (idx == i) return HomeMenuItem::SETTINGS_MENU;\n    return HomeMenuItem::NONE;",
    "    if (idx == i) return HomeMenuItem::SETTINGS_MENU;\n    if (idx == i + 1) return HomeMenuItem::LOTTOLOSA;\n    return HomeMenuItem::NONE;"
)
replace_once(
    "src/activities/home/HomeActivity.h",
    "  void onPluginsOpen();",
    "  void onPluginsOpen();\n  void onLottolosaOpen();"
)
replace_once(
    "src/activities/home/HomeActivity.cpp",
    '#include "fontIds.h"',
    '#include "fontIds.h"\n#include "activities/lottolosa/LottolosaActivity.h"'
)
replace_once(
    "src/activities/home/HomeActivity.cpp",
    "  int count = 4;  // File Browser, Library, File transfer, Settings",
    "  int count = 5;  // File Browser, Library, File transfer, Settings, Lottolosa"
)
replace_once(
    "src/activities/home/HomeActivity.cpp",
    "      case HomeMenuItem::SETTINGS_MENU:\n        onSettingsOpen();\n        break;",
    "      case HomeMenuItem::SETTINGS_MENU:\n        onSettingsOpen();\n        break;\n      case HomeMenuItem::LOTTOLOSA:\n        onLottolosaOpen();\n        break;"
)
replace_once(
    "src/activities/home/HomeActivity.cpp",
    "std::vector<const char*> menuItems = {tr(STR_BROWSE_FILES), tr(STR_LIBRARY), tr(STR_FILE_TRANSFER),\n                                        tr(STR_SETTINGS_TITLE)};\n  std::vector<UIIcon> menuIcons = {Folder, Library, Transfer, Settings};",
    'std::vector<const char*> menuItems = {tr(STR_BROWSE_FILES), tr(STR_LIBRARY), tr(STR_FILE_TRANSFER),\n                                        tr(STR_SETTINGS_TITLE), "Lottolosa"};\n  std::vector<UIIcon> menuIcons = {Folder, Library, Transfer, Settings, Book};'
)
replace_once(
    "src/activities/home/HomeActivity.cpp",
    "void HomeActivity::onPluginsOpen() { activityManager.goToPlugins(); }",
    "void HomeActivity::onPluginsOpen() { activityManager.goToPlugins(); }\n\nvoid HomeActivity::onLottolosaOpen() {\n  activityManager.pushActivity(std::make_unique<LottolosaActivity>(renderer, mappedInput));\n}"
)

print("Lottolosa native activity integrated into CrossPoint Home menu.")
