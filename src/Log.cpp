#include "Log.hpp"
#include "Settings.hpp"
#include <chrono>

namespace omega {

namespace {
std::array<InputEvent, kLogSize> g_buf{};
size_t g_head = 0, g_count = 0;
unsigned g_ver = 0;
std::chrono::steady_clock::time_point g_t0 = std::chrono::steady_clock::now();
}

void logReset() {
	g_head = 0;
	g_count = 0;
	++g_ver;
	g_t0 = std::chrono::steady_clock::now();
}

void logClear() {
	g_head = 0;
	g_count = 0;
	++g_ver;
}

void logPush(bool down, int button, bool isPlayer1, bool injected) {
	if (!state().inputLog) return;
	auto dt = std::chrono::duration<double>(std::chrono::steady_clock::now() - g_t0).count();
	g_buf[g_head] = InputEvent{dt, down, button, isPlayer1, injected};
	g_head = (g_head + 1) % kLogSize;
	if (g_count < kLogSize) g_count++;
	++g_ver;
}

size_t logCount() { return g_count; }

InputEvent const& logAt(size_t i) {
	return g_buf[(g_head + kLogSize - 1 - i) % kLogSize];
}

unsigned logVersion() { return g_ver; }

} // namespace omega
