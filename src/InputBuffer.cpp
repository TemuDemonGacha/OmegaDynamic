#include "InputBuffer.hpp"
#include "Settings.hpp"
#include <chrono>

namespace omega {

namespace {
using Clock = std::chrono::steady_clock;

bool g_held = false;        // real button state (injected events excluded)
bool g_pending = false;     // a press happened while airborne
bool g_releaseNext = false; // we injected a press; release it next frame
bool g_wasGround = true;
Clock::time_point g_pendT;

bool active(int mode) {
	auto& s = state();
	return s.bufferOn && modeSupportsBuffer(mode) && s.modes[mode].enabled;
}
} // namespace

bool modeSupportsBuffer(int mode) {
	return mode == 0 || mode == 2 || mode == 5 || mode == 6;
}

void bufferReset() {
	g_held = false;
	g_pending = false;
	g_releaseNext = false;
	g_wasGround = true;
}

void bufferOnButton(bool down, bool airborne, int mode) {
	g_held = down;
	if (down) {
		if (active(mode) && airborne) {
			g_pending = true;
			g_pendT = Clock::now();
		} else {
			g_pending = false;
		}
	}
}

BufferAction bufferOnFrame(bool onGround, bool dead, int mode) {
	if (g_releaseNext) {
		g_releaseNext = false;
		g_wasGround = onGround;
		return BufferAction::Release;
	}
	auto action = BufferAction::None;
	if (g_pending) {
		if (dead || !active(mode)) {
			g_pending = false;
		} else {
			double ms = std::chrono::duration<double, std::milli>(Clock::now() - g_pendT).count();
			if (ms > state().modes[mode].bufferMs) {
				g_pending = false;
			} else if (onGround && !g_wasGround) {
				g_pending = false;
				// If the player is still holding, vanilla already jumps on landing: do nothing.
				if (!g_held) {
					g_releaseNext = true;
					action = BufferAction::Press;
				}
			}
		}
	}
	g_wasGround = onGround;
	return action;
}

} // namespace omega
