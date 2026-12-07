// SPDX-License-Identifier: GPL-3.0-or-later
#include "snow_shot/presentation/modulepolicy.h"
#include <cstdio>
#include <cstdlib>
#include <initializer_list>

namespace {
using namespace snow_shot::presentation;
using Action = GlobalShortcutAction;

void require(bool condition, const char* message) {
    if (!condition) {
        std::fprintf(stderr, "%s\n", message);
        std::exit(1);
    }
}

constexpr std::initializer_list<Action> CaptureTriggers = {
    Action::Screenshot,          Action::ScreenshotDelay,      Action::ScreenshotPinToScreen,
    Action::ScreenshotOcr,       Action::ScreenshotOcrCopy,    Action::ScreenshotTranslation,
    Action::ScreenshotCopy,      Action::ScreenshotSave,       Action::ScreenshotQuickSave,
    Action::ScreenshotScrolling, Action::ScreenshotFullScreen, Action::ScreenshotFocusedWindow,
    Action::ScreenRecord,        Action::ScreenRecordCopy,     Action::GlobalCanvas,
};

void defaultsKeepScreenshotAndRackOn() {
    const ModuleState defaults;
    require(defaults.screenshot, "screenshots are enabled by default");
    require(defaults.rack, "the rack panel is enabled by default");
    require(!defaults.clipboardHistory, "clipboard history stays opt-in");
}

void disabledScreenshotRejectsEveryCaptureTrigger() {
    ModuleState modules;
    modules.screenshot = false;
    for (const Action action : CaptureTriggers) {
        require(isScreenshotModuleAction(action),
                "capture triggers belong to the screenshot module");
        require(!moduleAllowsAction(modules, action),
                "a disabled screenshot module rejects capture");
        require(moduleAllowsAction(ModuleState{}, action), "an enabled module accepts capture");
    }
}

void disabledScreenshotKeepsUnrelatedActions() {
    ModuleState modules;
    modules.screenshot = false;
    for (const Action action :
         {Action::OpenSettings, Action::OpenCaptureHistory, Action::PinClipboardContent,
          Action::ToggleGlobalShortcuts, Action::ToggleRack, Action::OpenScreenRecordingFolder}) {
        require(!isScreenshotModuleAction(action), "non-capture actions are outside the module");
        require(moduleAllowsAction(modules, action), "non-capture actions remain available");
    }
}

void clipboardRecordsWithoutRack() {
    ModuleState modules;
    modules.rack = false;
    modules.clipboardHistory = true;
    require(clipboardRecordingActive(modules), "clipboard history records while the rack is off");
    require(!rackPanelVisible(modules), "the rack panel stays hidden");
    modules.screenshot = false;
    require(clipboardRecordingActive(modules), "clipboard history ignores the screenshot module");
    modules.clipboardHistory = false;
    modules.rack = true;
    require(!clipboardRecordingActive(modules), "a disabled clipboard module stops recording");
    require(rackPanelVisible(modules), "the rack panel shows independently of the clipboard");
}

void rackEntriesFollowTheirModules() {
    ModuleState modules;
    modules.clipboardHistory = true;
    require(moduleAllowsAction(modules, Action::ToggleRack), "an enabled rack can be toggled");
    require(moduleAllowsAction(modules, Action::ToggleClipboardHistory),
            "clipboard history opens in an enabled rack");
    modules.rack = false;
    require(!moduleAllowsAction(modules, Action::ToggleRack), "a disabled rack ignores its toggle");
    require(!moduleAllowsAction(modules, Action::ToggleClipboardHistory),
            "clipboard history has no panel while the rack is off");
    modules.rack = true;
    modules.clipboardHistory = false;
    require(!moduleAllowsAction(modules, Action::ToggleClipboardHistory),
            "a disabled clipboard module ignores its toggle");
}
} // namespace

int main() {
    defaultsKeepScreenshotAndRackOn();
    disabledScreenshotRejectsEveryCaptureTrigger();
    disabledScreenshotKeepsUnrelatedActions();
    clipboardRecordsWithoutRack();
    rackEntriesFollowTheirModules();
    return 0;
}
