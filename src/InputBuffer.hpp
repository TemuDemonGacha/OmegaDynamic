#pragma once

namespace omega {

// Landing buffer: modes where "press shortly before landing" is meaningful.
// Cube, Ball, Robot, Spider. (Ship/Wave are hold modes; UFO/Swing have no ground-jump semantics.)
bool modeSupportsBuffer(int mode);

enum class BufferAction { None, Press, Release };

void bufferReset();

// Call for every REAL (non-injected) player-1 jump-button event.
void bufferOnButton(bool down, bool airborne, int mode);

// Call once per frame after the game update. Returns what the caller must inject.
BufferAction bufferOnFrame(bool onGround, bool dead, int mode);

} // namespace omega
