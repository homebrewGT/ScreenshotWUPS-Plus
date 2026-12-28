#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
plugin=${1:-screenshot.wps}
if [[ ! -s "$plugin" ]]; then echo "Supply a built screenshot.wps." >&2; exit 1; fi
dest=dist/ScreenshotWUPS-Plus-v0.7.1
if [[ -e "$dest" ]]; then echo "Move the existing $dest first." >&2; exit 1; fi
mkdir -p "$dest/sd/wiiu/screenshot-discord"
cp "$plugin" "$dest/screenshot.wps"
cp Configure-SD.cmd Configure-SD.ps1 LICENSE README.md START-HERE.md UPDATE.md RELEASE.md UPSTREAM.md NATIVE-WINDOWS.md "$dest/"
cp vendor/mbedtls/LICENSE "$dest/LICENSE-MbedTLS"
cp sd/wiiu/screenshot-discord/config.example.ini "$dest/sd/wiiu/screenshot-discord/"
echo "Community files ready in $dest"
