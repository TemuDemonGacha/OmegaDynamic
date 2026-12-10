#pragma once

namespace omega {

// Mega Hack style global functions (persisted separately from the UI settings).
struct Hacks {
	bool noclip = false;
	bool safeMode = true;  // blocks completing a level while cheats are active
	int speedPct = 100;    // 10..300 (%), 100 = normal
	bool autoClick = false;
	int clickMs = 100;     // auto-clicker: time between press/release changes
	bool unlockIcons = false;
	// level
	bool hitboxes = false;
	bool noShake = false;
	bool noMirror = false;
	bool noDeathFx = false;
	bool noTrail = false;
	bool solidWave = false;
	bool hideAttempts = false;
	bool exactPercent = false;
	// extra
	int fpsTarget = 0;        // 0 = leave the game's setting alone
	bool extrapolate = false; // visual only
	bool instantRespawn = false;
	bool hidePlayer = false;
	bool hideProgress = false;
	bool noNewBest = false;
};

Hacks& hacks();
void hacksLoad();
void hacksSave();

// True when any active function changes how the level plays out.
bool cheating();

// Applies the speed setting to the global scheduler.
void applySpeed();

// Applies the FPS bypass target (the screen refresh rate is still the ceiling).
void applyFps();

} // namespace omega
