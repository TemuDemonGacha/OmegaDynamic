# Changelog

## v0.3.0-alpha.1 (untested: not compiled or run yet)

Added:
- **Landing input buffer** (Cube, Ball, Robot, Spider only). If you press the jump button while airborne and land within the configured window (0-200 ms, per mode) with the button already released, the mod injects one press on the landing frame and the matching release on the next frame. If you are still holding at landing, vanilla behavior is untouched.
- Global buffer switch + per-mode enable and window in the Modos tab. Disabled by default; when off, nothing is injected.
- Safe handling of death/restart/new level: pending state is cleared on `resetLevel` and `PlayLayer::init`; no press is injected if the player is dead.
- Input log marks injected events with `(buf)`.

Limitations (by design, documented):
- Granularity is one frame: the injected press is processed after the frame in which landing was detected, so it lands about one frame later than a perfect click. It does not click between frames.
- Wall-clock window; not adjusted for practice speed changes.
- Player 1 only; dual-mode player 2 is untouched.
- Not a port or reimplementation of any other mod. Afterflow's internals were not available, so no equivalence is claimed.
- No predictive correction yet. Stage Fuerza/Timing and per-mode Etapa are stored but unused.
- Ship, Wave, UFO and Swing have no buffer.

Still not implemented: Frame Stepper, StartPos helpers, rounded corners.

## v0.2.0 (untested)

- Floating button, draggable control deck, themes, profiles/stages (stored), FPS counter, input log, versioned persistent settings.

## v0.1.0 - Phase 1: Foundation

- Project metadata, CMake setup, Android64 workflow, entry point that logs on load.
