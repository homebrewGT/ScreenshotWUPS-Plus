#include "sd_warmup.h"
#include "discord.h"
#include "runtime_options.h"
#include "frame_trace.h"
#include "main.h"
#include "config.h"
#include "retain_vars.hpp"
#include "thread.h"
#include "utils/logger.h"
#include "utils/utils.h"

#include <coreinit/title.h>
#include <notifications/notifications.h>

#include <wups.h>

#include <string>

// Mandatory plugin information.
WUPS_PLUGIN_NAME("ScreenshotWUPS+");
WUPS_PLUGIN_DESCRIPTION("Save screenshots to SD and optionally upload via Discord or ScreenUploader");
WUPS_PLUGIN_VERSION(VERSION_FULL);
WUPS_PLUGIN_AUTHOR("Maschell, homebrewGT");
WUPS_PLUGIN_LICENSE("GPL");

// FS Access
WUPS_USE_WUT_DEVOPTAB();

// Gets called once the loader exists.
INITIALIZE_PLUGIN() {
    initLogging();
    NotificationModule_InitLibrary();
    InitConfig();
    if (gEnabled) {
        InitNotificationModule();
    }
}

DEINITIALIZE_PLUGIN() {
    NotificationModule_DeInitLibrary();
    gButtonComboInstances.clear();
}


// Called whenever an application was started.
ON_APPLICATION_START() {
    initLogging();

    gShortNameEn = GetSanitizedNameOfCurrentApplication();
    RuntimeOptions::identify(OSGetTitleID(),gShortNameEn);
    SDWarmup::pending.cancel();
    gReadySinceFramesTV=gReadySinceFramesDRC=0;
    gInProgressNotificationDisplayedTV=gInProgressNotificationDisplayedDRC=false;
    gNotAvailableNotificationDisplayed=false;
    RuntimeOptions::cadence.reset();
    FrameTrace::head.store(0);
    gTakeScreenshotTV.state = SCREENSHOT_STATE_READY;
    gTakeScreenshotDRC.state = SCREENSHOT_STATE_READY;
    Discord::start();
    startFSIOThreads();

    if (!gThreadsRunning) Discord::stop();
    ApplyGameSpecificPatches();
    // Skip system titles, including the Wii U Menu.
    const auto type = uint32_t(OSGetTitleID() >> 32);
    if (gEnabled && !gBlockScreenshots && gThreadsRunning && (type==0x00050000 || type==0x00050002))
        SDWarmup::pending.arm(Discord::warmupDelay());
}

ON_APPLICATION_REQUESTS_EXIT() {
    SDWarmup::pending.cancel();
    Discord::requestStop();
    stopFSIOThreads();
    Discord::stop();
    deinitLogging();
}
