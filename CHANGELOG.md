# Changelog

## v0.2.0 (untested: not compiled or run yet)

Added (written, **not yet compiled or tested on a device**):
- Floating draggable button ("OD") in `PlayLayer`; tap opens the control deck.
- Draggable control deck with minimize/close, tabs: Tema, Etapas, Modos, Tools.
- Themes: Purple, Dark, Midnight, Neon, Custom (color cycling for background/accent/buttons/text), transparency, scale, animation intensity.
- All 8 mode profiles and 7 Dynamic stages with independent stored values.
- FPS counter (4 corner positions).
- Input log (ring buffer of 64 events, wall-clock timestamps, clearable). Only observes `GJBaseGameLayer::handleButton`; always forwards the original call.
- Persistent settings with a config version; invalid or unknown config falls back to defaults, values are clamped on load.

Not implemented yet:
- Input buffer / predictive correction (profile and stage values are stored but nothing consumes them).
- Frame Stepper.
- StartPos helpers.
- Rounded-corner customization.

## v0.1.0 - Phase 1: Foundation

- Project metadata, CMake setup, Android64 workflow, entry point that logs on load.
