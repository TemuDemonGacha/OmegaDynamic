# Omega Dynamic

Geometry Dash practice and gameplay-control mod for **Android64**, built with **Geode 6.0.0** for **GD 2.2091**.

> **Status: Phase 1 (project foundation).** The mod only loads and logs a message.
> No UI, input system or gameplay tools are implemented yet. See `CHANGELOG.md`.

## Roadmap

1. Foundation (this phase): metadata, CMake, Android64 CI
2. Interface: floating button + draggable control deck
3. Customization: themes, colors, scale, persistence
4. Game profiles and Dynamic stages
5. Utilities: FPS counter, frame stepper, StartPos helpers, input log
6. Input system
7. Stability and release

## Build

CI (recommended): push to GitHub; `.github/workflows/android.yml` builds Android64 and uploads a `.geode` artifact.

Local: install the Geode CLI and SDK, then:

```sh
geode build --platform android64
```

## Install

Copy the generated `omega.dynamic.geode` into the `geode/mods` folder of your Geometry Dash Android install (or install it through Geode).
