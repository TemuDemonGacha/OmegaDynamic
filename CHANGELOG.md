# Changelog

## v0.4.0-alpha.3 (untested on a device)

- New **Extra** tab: FPS bypass (60-360, capped by the screen refresh rate), frame extrapolation (experimental, visual only: camera and players), fast respawn, hide player, hide progress bar, no new best popup.
- Fix: in-level logic was in a `PlayLayer::update` that `PlayLayer` does not declare, so it likely never ran (in-level menu button, landing buffer, auto-clicker). Moved to `postUpdate`.

## v0.4.0-alpha.2 (untested on a device)

- **Global** tab: auto-clicker (adjustable interval), unlock all icons and colors (cosmetic).
- New **Nivel** tab: show hitboxes, no camera shake, no mirror portal, no death effect, no trail, solid wave trail, hide attempts, decimal percentage.
- Safe Mode now also counts auto-clicker, hitboxes and no mirror, and remembers if a cheat was used at any point of the attempt (turning it off before the end no longer counts).

## v0.4.0-alpha.1 (new direction: Mega Hack style mod menu; untested)

- New **Global** tab (replaces the old Etapas tab, which only stored unused values):
  - **Noclip**: ignores deaths (the anti-cheat spike still kills).
  - **Speedhack**: 0.10x-3.00x via the global scheduler time scale.
  - **Safe Mode** (default ON): with Noclip or non-1.00x speed active, `PlayLayer::levelComplete` is blocked and the attempt resets.
- Hack settings persist (written to disk on every change).
- Landing click buffer, FPS counter and input log kept.

Known limits:
- Safe Mode only blocks level completion, not percentages saved on death.
- Speedhack applies to the whole game (menus included), like Mega Hack's.
- Menu is a compact touch UI, not a pixel copy of Mega Hack.
- Dynamic Stages values are still stored in settings but no longer shown.

Not implemented: hitboxes, practice music, FPS bypass, replay/macros, auto-clicker, bypass tools.

## v0.3.0-alpha.3

- Settings flushed to disk on every change; overlay attached to the running scene in levels; floating button uses the repo's `logo.png`.

## v0.3.0-alpha.2

- Overlay attached to `UILayer` and `MenuLayer`; load banner and logging. Fix `PlayLayer::init` signature for GD 2.2091.

## v0.3.0-alpha.1

- Landing input buffer (Cube, Ball, Robot, Spider only), per-mode window, global switch (default off), injected events marked `(buf)` in the log.

## v0.2.0

- Floating button, draggable control deck, themes, FPS counter, input log, versioned persistent settings.

## v0.1.0 - Foundation

- Project metadata, CMake setup, Android64 workflow, entry point that logs on load.
