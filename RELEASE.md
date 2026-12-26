## ScreenshotWUPS+ v0.7.0 for Wii U Aroma

Take screenshots of the TV and GamePad, save lossless PNG originals to SD, and optionally share directly from the Wii U to Discord. Matched screenshots post TV first. The TV shortcut also works while holding gameplay buttons.

Download **ScreenshotWUPS-Plus-v0.7.0.zip** for the plugin and setup files. The automatically generated source archives are for building from source.

1. Turn off the console and back up the existing screenshot plugin outside the plugins folder.
2. Put the new `screenshot.wps` in `sd:/wiiu/environments/aroma/plugins/`. Keep only one copy.
3. Open **L + D-pad Down + Minus → ScreenshotWUPS+ v0.7.0**. New installations capture both screens with TV + D-pad Left. Existing settings carry over.

Sharing is off on a fresh install. See [setup instructions](https://github.com/homebrewGT/ScreenshotWUPS-Plus/blob/v0.7.0/START-HERE.md) for ScreenUploader or a Discord webhook. Generate a private seed for each console. Existing users should keep their config.ini and seed.bin.

### Performance and limitations

* With configured sharing, eligible games perform a temporary 4 KiB SD write after 30 seconds by default. Change the delay or disable warmup in Aroma. Restart the game after changing settings.
* A capture before warmup cancels the pending write. A capture or exit during the write can wait for it. SD timing varies by game and card.
* Performance logging is off by default. Diagnostic logs include the game name, title ID and captured dimensions.
* The previous test build was exercised on a Wii U. The final version has separate host and build checks. Please report issues without sharing your credentials, seed or private screenshots.

Based on [ScreenshotWUPS](https://github.com/wiiu-env/ScreenshotWUPS) by Maschell. Maintained by homebrewGT. Licensed under GPL-3.0.
