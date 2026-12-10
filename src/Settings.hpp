#pragma once
#include <Geode/Geode.hpp>
#include <array>

namespace omega {

constexpr int kModes = 8;
constexpr int kStages = 7;
constexpr int kPresets = 5; // 4 built-in + Custom

inline constexpr const char* kModeNames[kModes] = {
	"Cube", "Ship", "Ball", "UFO", "Wave", "Robot", "Spider", "Swing"
};
inline constexpr const char* kStageNames[kStages] = {
	"Dynamic 1", "Dynamic 2", "Dynamic 3", "Dynamic 4", "Extreme", "Custom 1", "Custom 2"
};
inline constexpr const char* kPresetNames[kPresets] = {
	"Purple", "Dark", "Midnight", "Neon", "Custom"
};

// Packed 0xRRGGBB colors.
struct Colors {
	int bg, accent, button, text;
};

struct ModeProfile {
	bool enabled = false;
	int bufferMs = 60;
	int stage = 0;
};

struct StageCfg {
	int strength = 50;
	int timingMs = 60;
};

struct State {
	// appearance
	int preset = 0;
	Colors custom{0x2A1245, 0xB36BFF, 0x4B2A7A, 0xFFFFFF};
	int opacity = 235;   // 60..255
	int scalePct = 80;   // 50..150
	int anim = 2;        // 0..3
	// positions (-1 = unset, use default)
	double fabX = -1, fabY = -1, deckX = -1, deckY = -1;
	// tools
	bool fps = false;
	int fpsCorner = 0;   // 0 TL, 1 TR, 2 BL, 3 BR
	bool inputLog = false;
	// input buffer
	bool bufferOn = false; // master switch
	int curMode = 0;
	int curStage = 0;
	std::array<ModeProfile, kModes> modes{};
	std::array<StageCfg, kStages> stages{}; // stored only; not consumed by the buffer yet
};

State& state();
void load();
void save();
Colors themeColors();

} // namespace omega
