# Changelog

## v0.3.0-alpha.3 (compile status: see CI; untested on device)

- Fix: settings not persisting. Saved values were only written on a clean game exit; on Android the app is usually killed in the background. `save()` now calls `Mod::saveData()` after every change. A `settings loaded` line is written to the Geode log on startup.
- Fix: button missing inside levels. The overlay is now attached to the running scene (from `PlayLayer::update`, once) instead of `PlayLayer`/`UILayer`. The `UILayer` hook was removed.
- Floating button now uses the repo's `logo.png` (copied to `resources/logo.png` by CMake and loaded as `"logo.png"_spr`) instead of the `GJ_button_01.png` frame, which rendered as a missing texture. If the logo can't be loaded, a plain accent square with "OD" is drawn.
- Banner `Omega Dynamic <version> (menu|level)` still shows for 3 s when the overlay is created.

## v0.3.0-alpha.2

- Overlay attached to `UILayer` and `MenuLayer`; load banner and logging. Fix `PlayLayer::init` signature for GD 2.2091.

## v0.3.0-alpha.1

- Landing input buffer (Cube, Ball, Robot, Spider only). Press while airborne, land within the window (0-200 ms) with the button released: one press is injected on the landing frame and released on the next. If you are still holding, vanilla behavior is untouched.
- Global switch + per-mode enable and window. Off by default.
- Pending state is cleared on `resetLevel` and `PlayLayer::init`; nothing is injected when the player is dead.
- Input log marks injected events with `(buf)`.

Limitations:
- One-frame granularity (no clicks between frames); wall-clock window; player 1 only.
- Not a port of any other mod; no equivalence with Afterflow is claimed.
- No predictive correction. Stage Fuerza/Timing and per-mode Etapa are stored but unused.
- Ship, Wave, UFO and Swing have no buffer.

Still not implemented: Frame Stepper, StartPos helpers, rounded corners.

## v0.2.0

- Floating button, draggable control deck, themes, profiles/stages (stored), FPS counter, input log, versioned persistent settings.

## v0.1.0 - Phase 1: Foundation

- Project metadata, CMake setup, Android64 workflow, entry point that logs on load.
