# Omega Dynamic

Geometry Dash practice and gameplay-control mod for **Android64**, built with **Geode 6.1.0** for **GD 2.2091**.

> **v0.3.0-alpha.1 is untested.** It has not been compiled or run on a device. See `CHANGELOG.md`.

## Status

| Feature | Status |
|---|---|
| Floating button + draggable deck, minimize | written, untested |
| Themes, colors, transparency, scale, animation | written, untested |
| Persistent settings (versioned, clamped) | written, untested |
| FPS counter | written, untested |
| Input log | written, untested |
| Landing input buffer (Cube/Ball/Robot/Spider) | written, untested |
| Stages / per-mode stage (stored values) | stored only, no effect yet |
| Predictive correction | **not implemented** |
| Frame Stepper | **not implemented** |
| StartPos helpers | **not implemented** |
| Rounded corners option | **not implemented** |

## Input buffer behavior

Press jump while airborne; if you touch the ground within the window and your finger is already up, the mod performs the jump on landing (one-frame granularity). If you are still holding, the vanilla game handles it. Off by default.

## Build

CI: `.github/workflows/android.yml` builds Android64 and uploads a `.geode` artifact.

Local: install the Geode CLI and SDK, then `geode build --platform android64`.

## Install

Copy `omega.dynamic.geode` into the `geode/mods` folder of your Geometry Dash Android install.
