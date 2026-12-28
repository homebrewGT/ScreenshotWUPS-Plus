# ScreenshotWUPS+

Capture the TV and GamePad on Wii U and optionally share screenshots with Discord directly from the console. No computer needs to stay running.

**v0.7.1 · Release for Aroma**
[Setup](START-HERE.md) · [Upgrade and test](UPDATE.md) · [Windows build](NATIVE-WINDOWS.md) · [Review notes](UPSTREAM.md)

This is homebrewGT’s fork of [ScreenshotWUPS by Maschell](https://github.com/wiiu-env/ScreenshotWUPS). The original capture controls and per-game, per-day screenshot folders are preserved. Sharing was inspired by [sys-screenuploader](https://github.com/bakatrouble/sys-screenuploader).

## Nano Assault Neo and The Cave

Both games use deferred capture and skip SD warmup. Wait for saving and sharing to finish before pressing again. The plugin can skip busy requests or discard an incomplete copy. Only Nano checks for socket library cleanup before uploading. This does not restore discontinued online rankings.

homebrewGT tested development builds extensively on a real Wii U, including cold boots, Game Over, repeated presses, game switches and Discord delivery. See [hardware results and known limitations](UPSTREAM.md).

## Install

1. Use an up-to-date Aroma environment with [WiiUPluginLoaderBackend](https://github.com/wiiu-env/WiiUPluginLoaderBackend), [MemoryMappingModule](https://github.com/wiiu-env/MemoryMappingModule) and [NotificationModule](https://github.com/wiiu-env/NotificationModule).
2. Download the [community ZIP](https://github.com/homebrewGT/ScreenshotWUPS-Plus/releases/latest) and extract `screenshot.wps`, or build it locally. With the console off, back up the original outside the plugins directory. Put the replacement in `sd:/wiiu/environments/aroma/plugins/`. Load only one screenshot plugin.
3. Open Aroma with **L + D-pad Down + Minus** and select **ScreenshotWUPS+ v0.7.1**. Fresh installs use **TV + D-pad Left** to capture both screens in PNG. Existing preferences carry over.
4. Optional sharing requires [private setup](START-HERE.md) and the **Auto-upload screenshots** switch. Before enabling it, verify the destination in a private channel. Anything visible on the selected screens can be posted.

## Features

| Option | Fresh install |
| --- | --- |
| Auto-upload screenshots | Off |
| Local originals | Lossless PNG. JPEG and BMP remain available |
| Shared images | In PNG mode, quality-80 JPEG prepared in memory with PNG fallback |
| Order | TV first for a matched pair, then GamePad |
| SD warmup | Enabled for configured uploads after 30 seconds in eligible games |
| Performance logging | Off |

A blue notice tracks saving, green confirms service acceptance and red reports a problem. An upload can succeed even if the local save later fails. Forwarding service acceptance does not guarantee Discord delivery. When an upload is already in progress, disabling sharing may not stop that transfer.

Do not publish a destination ID, webhook, configured SD folder or seed. For community installs share the clean package, then distribute access separately. Each console generates its own seed. If you use ScreenUploader, that third-party service receives your screenshots.

## Build and test

On Windows with devkitPro use [Build-Native.cmd](Build-Native.cmd). With Docker Desktop in Linux containers mode use [Build.cmd](Build.cmd). On Linux with Docker, run the following from a clean checkout.

```sh
docker build -t screenshotwups-plus .
docker run --rm -v "$PWD:/project" -w /project screenshotwups-plus make -j2
```

Run `sh tests/build-host.sh` on Linux with GCC, Python 3, OpenSSL, Make and libpng development headers. Use a separate tree for cross-compilation or clean the bundled library first. The workflow builds the plugin and a clean community package after the host tests.

## Credits and license

Original plugin by Maschell. ScreenshotWUPS+ maintained by homebrewGT. See [GPL-3.0](LICENSE) and the [bundled Mbed TLS license](vendor/mbedtls/LICENSE). The two projects have separate maintainers. This release is unaffiliated with Nintendo or Discord.

## Community packaging

After a successful native build, run `bash package-community.sh native-output/screenshot.wps` from the project in MSYS2. For a Docker build run `bash package-community.sh`. Share the contents of `dist/ScreenshotWUPS-Plus-v0.7.1` with the matching source revision. This script uses a fixed file list and refuses to merge into a previous package.
