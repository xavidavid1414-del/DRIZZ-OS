# DRIZZ PHONE

A phone-style homebrew environment for the **New Nintendo 2DS XL**, built to run directly on the console over its own Wi-Fi connection.

DRIZZ PHONE is a companion experience for the DRIZZ OS ecosystem. It is not an Android port and does not depend on a Redmi or another phone as a relay.

## Product goal

Provide one touch-friendly launcher for communication and short-form media, with honest support labels:

- **DRIZZ Chat** — investigate legitimate routes to real WhatsApp conversations. WhatsApp's consumer app protocol is not a public client API; the Business Cloud API is not a drop-in replacement for personal chats.
- **DRIZZ TikTok** — investigate supported ways to discover and play real TikTok videos. The official Display API is authorization-scoped and is not the general-purpose For You feed.
- **DRIZZ Social** — investigate supported Instagram content and playback. The official Instagram APIs do not expose the full consumer app experience or algorithmic feed.

No fake login pages, credential collection, unofficial account scraping, or claims of compatibility without device tests.

## Hardware target

- New Nintendo 2DS XL
- Luma3DS 13.4
- System version 11.17.0-50U
- FBI for CIA installation
- Native homebrew built with devkitPro/devkitARM
- Direct console Wi-Fi; no phone relay

## Technical direction

The console has limited memory and an old browser engine. A modern web app cannot simply be copied onto it. The project will use a lightweight native launcher and evaluate carefully scoped remote web/service components only where the console can safely render and decode the result.

The NetSurf 3DS port is a research candidate, not a proven solution for modern social platforms. It is a work in progress and its current JavaScript limitations prevent treating it as a ready-made TikTok/Instagram/WhatsApp client.

## Initial milestones

1. **Feasibility and native shell** — verify toolchain, create a bootable 3DSX app, render the dual-screen launcher, handle touch/buttons, and test Wi-Fi capability.
2. **Media compatibility spike** — test HTTPS, modern TLS, HTML/CSS/JS requirements, video codecs, buffering and memory on the actual New 2DS XL.
3. **DRIZZ Chat spike** — only proceed with an authorized and technically supported messaging route; never collect a WhatsApp password or session token.
4. **TikTok and Instagram spikes** — use official, permitted access and test real video playback; clearly label unavailable features.
5. **Packaging and QA** — build `.3dsx`; produce `.cia` only after packaging/signing tooling and install tests are verified.

## Current status

**Planning/scaffold only.** No application binary has been built or tested yet. The first implementation target is the native dual-screen shell, not a promise that all three commercial services already work.

## Build environment

Use devkitPro with devkitARM and libctru. The initial CI should compile a minimal native `.3dsx` homebrew application. CIA packaging is a separate verified step and must not be claimed until it succeeds.

## Safety and privacy

- Never ask users to enter third-party passwords into DRIZZ PHONE.
- Use official OAuth flows only if a platform explicitly supports the required client type and redirect model.
- Keep credentials and tokens out of source control and logs.
- Do not bypass platform access controls or scrape private account data.
