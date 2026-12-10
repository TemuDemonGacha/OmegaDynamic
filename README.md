# Omega Dynamic

Mod menu for **Geometry Dash Android64** (GD 2.2091, Geode 6.1.0), inspired by the PC Mega Hack menu. Touch-friendly floating button + draggable menu.

> **v0.4.0-alpha.1 is untested on a device.** See `CHANGELOG.md`.

## Functions

| Function | Status |
|---|---|
| Floating button (logo) + draggable menu, minimize | written, being tested |
| Themes / colors / transparency / scale / animation | written, being tested |
| Persistent settings | written, being tested |
| Noclip | written, untested |
| Speedhack (0.10x - 3.00x) | written, untested |
| Safe Mode (blocks level completion while Noclip/speed are active) | written, untested; **on by default** |
| FPS counter | written, being tested |
| Input log | written, being tested |
| Landing click buffer (Cube/Ball/Robot/Spider) | written, untested |
| Show hitboxes, practice music, FPS bypass, auto-clicker, replay/macros, icon/bypass tools, etc. | **not implemented** |

The menu is not a copy of Mega Hack and does not claim feature parity with it.

## Safe Mode

With Noclip on or speed different from 1.00x, completing a level is blocked and the attempt resets. This keeps cheated runs out of your progress. Safe Mode can be turned off in the Global tab at your own risk. It only blocks completion; it does not stop other progress such as percentages saved on death.

## Build

CI: `.github/workflows/android.yml` builds Android64 and uploads a `.geode` artifact. Local: Geode CLI + SDK, then `geode build --platform android64`.

## Install

Copy `omega.dynamic.geode` into the `geode/mods` folder of your Geometry Dash Android install.
