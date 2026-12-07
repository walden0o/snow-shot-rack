// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef SNOW_SHOT_PRESENTATION_MODULEPOLICY_H
#define SNOW_SHOT_PRESENTATION_MODULEPOLICY_H

#include "snow_shot/presentation/globalshortcuttypes.h"

// Window-free decisions for the independently switchable feature modules.
namespace snow_shot::presentation {
struct ModuleState {
    bool screenshot = true;
    bool clipboardHistory = false;
    bool rack = true;
};

// Every action that starts a capture, recording or screen annotation belongs to
// the screenshot module, whichever entry point (shortcut, tray, toolbar) sent it.
[[nodiscard]] constexpr bool isScreenshotModuleAction(GlobalShortcutAction action) {
    switch (action) {
    case GlobalShortcutAction::Screenshot:
    case GlobalShortcutAction::ScreenshotDelay:
    case GlobalShortcutAction::ScreenshotPinToScreen:
    case GlobalShortcutAction::ScreenshotOcr:
    case GlobalShortcutAction::ScreenshotOcrCopy:
    case GlobalShortcutAction::ScreenshotTranslation:
    case GlobalShortcutAction::ScreenshotCopy:
    case GlobalShortcutAction::ScreenshotSave:
    case GlobalShortcutAction::ScreenshotQuickSave:
    case GlobalShortcutAction::ScreenshotScrolling:
    case GlobalShortcutAction::ScreenshotFullScreen:
    case GlobalShortcutAction::ScreenshotFocusedWindow:
    case GlobalShortcutAction::ScreenRecord:
    case GlobalShortcutAction::ScreenRecordCopy:
    case GlobalShortcutAction::GlobalCanvas:
        return true;
    default:
        return false;
    }
}

[[nodiscard]] constexpr bool moduleAllowsAction(const ModuleState& modules,
                                                GlobalShortcutAction action) {
    if (isScreenshotModuleAction(action))
        return modules.screenshot;
    if (action == GlobalShortcutAction::ToggleRack)
        return modules.rack;
    if (action == GlobalShortcutAction::ToggleClipboardHistory)
        return modules.clipboardHistory && modules.rack;
    return true;
}

// Clipboard history runs in the background even while the rack panel is off.
[[nodiscard]] constexpr bool clipboardRecordingActive(const ModuleState& modules) {
    return modules.clipboardHistory;
}

[[nodiscard]] constexpr bool rackPanelVisible(const ModuleState& modules) {
    return modules.rack;
}
} // namespace snow_shot::presentation
#endif
