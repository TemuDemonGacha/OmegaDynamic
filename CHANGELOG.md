# Changelog

## v0.3.0-alpha.2 (untested on device)

- Fix: the button did not appear. The overlay was attached to `PlayLayer`; it is now attached to `UILayer` (screen-space HUD) in levels.
- Also attached to the main menu so you can check the mod loads without opening a level.
- A 3-second banner `Omega Dynamic <version> (menu|level)` is shown when the overlay is created, and the same is written to the Geode log. Banner visible + no button = button problem; no banner = mod/hook not running.
- Fix: `PlayLayer::init` signature for GD 2.2091.

## v0.3.0-alpha.1 (compiled in CI, untested on device)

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
