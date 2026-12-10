#pragma once
#include <array>
#include <cstddef>

namespace omega {

constexpr size_t kLogSize = 64;

struct InputEvent {
	double t = 0;      // seconds since level start (wall clock)
	bool down = false;
	int button = 0;
	bool p1 = true;
};

// Fixed ring buffer: no allocations while playing. No-op unless input logging is enabled.
void logPush(bool down, int button, bool isPlayer1);
void logReset();   // new level: clear + restart clock
void logClear();   // clear only
size_t logCount();
InputEvent const& logAt(size_t i); // 0 = newest
unsigned logVersion();

} // namespace omega
