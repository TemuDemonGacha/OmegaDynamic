# Omega Dynamic

Geometry Dash practice and gameplay-control mod for **Android64**, built with **Geode 6.1.0** for **GD 2.2091**.

> **v0.2.0 is untested.** It has not been compiled or run on a device. See `CHANGELOG.md`.

## Status

| Feature | Status |
|---|---|
| Floating button + draggable deck, minimize | written, untested |
| Themes, colors, transparency, scale, animation | written, untested |
| Persistent settings (versioned, clamped) | written, untested |
| 8 mode profiles / 7 stages (stored values) | written, untested; values not consumed yet |
| FPS counter | written, untested |
| Input log | written, untested |
| Input buffer / predictive correction | **not implemented** |
| Frame Stepper | **not implemented** |
| StartPos helpers | **not implemented** |
| Rounded corners option | **not implemented** |

## Build

CI: `.github/workflows/android.yml` builds Android64 and uploads a `.geode` artifact.

Local: install the Geode CLI and SDK, then `geode build --platform android64`.

## Install

Copy `omega.dynamic.geode` into the `geode/mods` folder of your Geometry Dash Android install.
