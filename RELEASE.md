## ScreenshotWUPS+ v0.7.1 for Wii U Aroma

Take screenshots of the TV and GamePad, save lossless PNG originals to SD, and optionally share directly from the Wii U to Discord. Matched screenshots post TV first. The TV shortcut also works while holding gameplay buttons.

Download **ScreenshotWUPS-Plus-v0.7.1.zip** for the plugin and setup files. The automatically generated source archives are for building from source.

1. Turn off the console and back up the existing screenshot plugin outside the plugins folder.
2. Put the new `screenshot.wps` in `sd:/wiiu/environments/aroma/plugins/`. Keep only one copy.
3. Open **L + D-pad Down + Minus → ScreenshotWUPS+ v0.7.1**. New installations capture both screens with TV + D-pad Left. Existing settings carry over.

Sharing is off on a fresh install. See [setup instructions](https://github.com/homebrewGT/ScreenshotWUPS-Plus/blob/v0.7.1/START-HERE.md) for ScreenUploader or a Discord webhook. Generate a private seed for each console. Existing users should keep their config.ini and seed.bin.

### Nano Assault Neo and The Cave

Both games now support deferred TV and GamePad capture. Wait for saves and uploads to finish before pressing again. Busy requests may be skipped. If a copy cannot be verified, the plugin discards it. Nano also checks for socket cleanup before an upload. The Cave never runs this recovery. Both games skip SD warmup.

**homebrewGT extensively tested development builds on a real Wii U**, including cold boots, repeated captures, level changes, Game Over and Discord delivery. A Nano cold boot produced 40 successful uploads. A separate run switching from Nano to The Cave and back saved all 12 images and received 12 HTTP 200 responses. See the [hardware results and limitations](https://github.com/homebrewGT/ScreenshotWUPS-Plus/blob/v0.7.1/UPSTREAM.md).

### Performance and limitations

* With configured sharing, eligible games perform a temporary 4 KiB SD write after 30 seconds by default. Change the delay or disable warmup in Aroma. Restart the game after changing settings.
* A capture before warmup cancels the pending write. A capture or exit during the write can wait for it. SD timing varies by game and card.
* Performance logging is off by default. Diagnostic logs include the game name, title ID and captured dimensions.
* An earlier Nano test build hung near Game Over during concurrent FTP activity. Later runs completed. The cause remains uncertain. The final logging and packaging changes have not had a separate hardware run. Please report issues without sharing your credentials, seed or private screenshots.

Based on [ScreenshotWUPS](https://github.com/wiiu-env/ScreenshotWUPS) by Maschell. Maintained by homebrewGT. Licensed under GPL-3.0.
