#pragma once

namespace omega {

// Mega Hack style global functions (persisted separately from the UI settings).
struct Hacks {
	bool noclip = false;
	bool safeMode = true;  // blocks completing a level while cheats are active
	int speedPct = 100;    // 10..300 (%), 100 = normal
};

Hacks& hacks();
void hacksLoad();
void hacksSave();

// True when any active function changes how the level plays out.
bool cheating();

// Applies the speed setting to the global scheduler.
void applySpeed();

} // namespace omega
