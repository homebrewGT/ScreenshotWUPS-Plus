# Upstream review draft

Base commit [d6b2fc8](https://github.com/wiiu-env/ScreenshotWUPS/commit/d6b2fc846ba09dae10611495122fa5e99adf3970) in wiiu-env/ScreenshotWUPS. This is a local review draft. No upstream pull request is included.

## Proposed title

Add optional TV-first screenshot sharing and preserve lossless PNG saves

## Proposed description

This fork lets Aroma users opt into sending screenshots directly from Wii U to a Discord webhook or a ScreenUploader destination. Sharing starts disabled. For PNG captures, a background worker can send a RAM-only JPEG before local saving finishes. Each result is reported independently. On a paired capture, TV goes first. The TV-only shortcut accepts held gameplay buttons.

The build includes Mbed TLS and a small root set. Review the dependency maintenance cost, private seed provisioning, certificate updates, consent and third-party forwarding before merging. Keep private setup files outside version control. The project retains the upstream license and the vendor license.

## Suggested review order

1. Input and capture lifecycle in function_patcher.cpp, screenshot_utils.cpp and thread.cpp. Check interaction with other TV shortcuts and low-refresh apps.
2. PNG streaming, original-file fallback and worker priority. Compare actual 1080p memory pressure, SD stalls and failed writes.
3. Destination parsing and transport in endpoint.cpp and direct.cpp. Review limits, certificate validation, shutdown and credential handling.
4. Upload ordering and lifetime in upload_order.h and discord.cpp. Review queue saturation, disable-during-upload and log timing.
5. Aroma options, SD setup, docs and host tests. Consider whether the maintainer prefers the transport in a separate plugin.

## Before submitting

Use a fresh branch from the base commit. Review the current source changes against upstream. Review the SD warmup defaults, title metadata logging and shutdown changes separately. Keep credentials, seeds, logs and local build outputs out of the diff. Run the host suite and console checks in UPDATE.md before submitting.

## Testing notes for the pull request

RC3 was exercised on hardware in Mario Kart 8, Super Smash Bros., Kirby and the Rainbow Curse, and Axiom Verge. All 30 recorded images saved and received HTTP 200 in the last multi-game run. The tester reported smooth gameplay, with some submission gaps recorded around loading. These results apply to RC3 only. v0.7.0 needs a separate hardware pass.

Compare src, tests and Makefile with the upstream base before reviewing bundled dependencies. Include host results, a clean Wii U build, and observations from v0.7.0 before requesting upstream review.
