# DRIZZ PHONE — Android 6.0 feasibility assessment

**Date:** 2026-11-29  
**Target:** New Nintendo 2DS XL (JAN-001), Luma3DS 13.4, system 11.17.0-50U  
**Display goal:** lower touchscreen only  
**Status:** research; no Android build or boot image exists.

## Executive conclusion

A conventional, Android-6.0-compatible port is **not a realistic target for this hardware**. The primary blocker is CPU/ABI compatibility, not the number of screens:

- The New Nintendo 2DS XL belongs to the New 3DS hardware family and uses an ARM11-class CPU. The 3DS-Linux project explicitly targets ARMv6 hardware.
- Android 6.0's Compatibility Definition Document requires supported Android native ABIs to include Advanced SIMD (NEON). The Android NDK documentation says `armeabi-v7a` binaries are incompatible with ARMv5/ARMv6 devices.
- The console has 256 MB FCRAM on New models. That is the entire physical memory pool, not memory reserved for Android; kernel, graphics, services and applications would all compete for it.
- No Android device tree, Android HAL set, GPU driver, audio HAL, touchscreen integration or Android Wi-Fi stack for this console has been identified.

Using only the lower screen simplifies the display layout and avoids needing a dual-screen UI, but it does **not** change the CPU instruction set, add NEON, increase RAM, or create missing drivers.

## Evidence

### Hardware and existing Linux work

The 3DS-Linux project reports:
- booting on New 3DS and New 2DS XL, including through Luma3DS;
- 256 MB FCRAM usable on New models;
- a virtual keyboard on the lower touchscreen;
- graphics output on the upper display;
- SD access, controls and Atheros AR6014 Wi-Fi support;
- sound is not working;
- it cannot boot from Horizon OS after Horizon has taken control.

Source: https://3dslinux.org/

The official Nintendo New Nintendo 2DS XL manual lists the lower touch display as 320 × 240 and Wi-Fi as IEEE 802.11b/g:
https://www.nintendo.com/eu/media/downloads/support_1/new_nintendo_3ds/NewNintendo2DSXL_OperationsManual_ESP.pdf

Hardware reference for New 3DS-family CPU/FCRAM details:
https://www.3dbrew.org/wiki/Hardware

### Android 6 ABI requirement

Android 6.0 Compatibility Definition Document, section 3.3.1, requires supported Android ABIs to include Advanced SIMD (NEON):
https://source.android.com/docs/compatibility/6.0/android-6.0-cdd

Android NDK ABI documentation states that `armeabi-v7a` is incompatible with ARMv5/ARMv6 devices:
https://developer.android.com/ndk/guides/abis

Therefore, a normal Android 6.0 application environment cannot simply be built for the console's ARMv6 CPU. A custom non-standard port would require substantial platform/runtime and native-library changes, and would not guarantee compatibility with WhatsApp or other modern apps.

## What can be reused

The existing 3DS-Linux work is a useful **hardware-enablement reference**, not an Android base that can be dropped in:
- Linux kernel and device-tree work for the console;
- FIRM Linux Loader and ARM9 firmware communication code;
- touchscreen, framebuffer, buttons, SD and Wi-Fi research;
- boot procedure and reversible SD-card-based experiments.

Upstream project organization:
https://github.com/linux-3ds

Repositories:
- https://github.com/linux-3ds/linux
- https://github.com/linux-3ds/firm_linux_loader
- https://github.com/linux-3ds/arm9linuxfw

Any code reuse must retain required copyright notices and comply with each repository's license. No source code has been copied into DRIZZ PHONE yet.

## Recommended project decision

Do not promise or label a build as Android 6.0. Keep Android 6 as a research question, not the implementation baseline.

Recommended next milestone:
1. Audit the upstream Linux kernel, loader, ARM9 firmware and licenses.
2. Verify the existing 3DS-Linux boot procedure and exact compatibility with model JAN-001.
3. Create a DRIZZ PHONE Linux-based, lower-screen-only touch interface as a separate experimental branch/target.
4. Test Wi-Fi, TLS, browser engine, JavaScript, video decoding and available memory on the actual console.
5. Only revisit Android if a credible ARMv6-compatible Android runtime and the necessary HAL/drivers are found.

## WhatsApp caveat

Android 6 being the selected historical target version would not itself guarantee WhatsApp. The console has no cellular modem or SIM; WhatsApp account registration and current app compatibility are separate requirements. Do not promise WhatsApp installation or login until tested against the current official requirements.

## Safety

Do not replace the console's NAND, overwrite Luma3DS, or alter the original system installation for these experiments. Keep test payloads and Linux files on the microSD and preserve a verified recovery path. Do not install an unverified Android image.
