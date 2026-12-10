#include "Settings.hpp"
#include <algorithm>

using namespace geode::prelude;

namespace omega {

namespace {
State g;
constexpr int kCfgVersion = 1;

const Colors kPresetColors[4] = {
	{0x2A1245, 0xB36BFF, 0x4B2A7A, 0xFFFFFF}, // Purple
	{0x151515, 0x9E9E9E, 0x2C2C2C, 0xEEEEEE}, // Dark
	{0x0B1230, 0x4C7DFF, 0x1A2655, 0xDDE6FF}, // Midnight
	{0x0A0A12, 0x39FF14, 0x1B1B2E, 0xF0FFF0}, // Neon
};

int geti(std::string const& k, int d, int lo, int hi) {
	return std::clamp(Mod::get()->getSavedValue<int>(k, d), lo, hi);
}
int getc(std::string const& k, int d) {
	return std::clamp(Mod::get()->getSavedValue<int>(k, d), 0, 0xFFFFFF);
}
void seti(std::string const& k, int v) { Mod::get()->setSavedValue<int>(k, v); }
} // namespace

State& state() { return g; }

Colors themeColors() {
	if (g.preset >= 0 && g.preset < 4) return kPresetColors[g.preset];
	return g.custom;
}

void load() {
	auto* m = Mod::get();
	// Missing or unknown config version -> start from safe defaults.
	if (m->getSavedValue<int>("cfg-version", 0) != kCfgVersion) {
		g = State{};
		save();
		return;
	}
	g.preset = geti("preset", 0, 0, kPresets - 1);
	g.custom.bg = getc("c-bg", g.custom.bg);
	g.custom.accent = getc("c-accent", g.custom.accent);
	g.custom.button = getc("c-button", g.custom.button);
	g.custom.text = getc("c-text", g.custom.text);
	g.opacity = geti("opacity", 235, 60, 255);
	g.scalePct = geti("scale", 80, 50, 150);
	g.anim = geti("anim", 2, 0, 3);
	g.fabX = m->getSavedValue<double>("fab-x", -1);
	g.fabY = m->getSavedValue<double>("fab-y", -1);
	g.deckX = m->getSavedValue<double>("deck-x", -1);
	g.deckY = m->getSavedValue<double>("deck-y", -1);
	g.fps = m->getSavedValue<bool>("fps", false);
	g.fpsCorner = geti("fps-corner", 0, 0, 3);
	g.inputLog = m->getSavedValue<bool>("input-log", false);
	g.bufferOn = m->getSavedValue<bool>("buffer-on", false);
	g.curMode = geti("cur-mode", 0, 0, kModes - 1);
	g.curStage = geti("cur-stage", 0, 0, kStages - 1);
	for (int i = 0; i < kModes; i++) {
		auto p = fmt::format("mode{}-", i);
		g.modes[i].enabled = m->getSavedValue<bool>(p + "on", false);
		g.modes[i].bufferMs = geti(p + "buf", 60, 0, 200);
		g.modes[i].stage = geti(p + "stage", 0, 0, kStages - 1);
	}
	for (int i = 0; i < kStages; i++) {
		auto p = fmt::format("stage{}-", i);
		g.stages[i].strength = geti(p + "str", 50, 0, 100);
		g.stages[i].timingMs = geti(p + "time", 60, 0, 200);
	}
	log::info("Omega Dynamic: settings loaded (preset {}, scale {}%)", g.preset, g.scalePct);
}

void save() {
	auto* m = Mod::get();
	seti("cfg-version", kCfgVersion);
	seti("preset", g.preset);
	seti("c-bg", g.custom.bg);
	seti("c-accent", g.custom.accent);
	seti("c-button", g.custom.button);
	seti("c-text", g.custom.text);
	seti("opacity", g.opacity);
	seti("scale", g.scalePct);
	seti("anim", g.anim);
	m->setSavedValue<double>("fab-x", g.fabX);
	m->setSavedValue<double>("fab-y", g.fabY);
	m->setSavedValue<double>("deck-x", g.deckX);
	m->setSavedValue<double>("deck-y", g.deckY);
	m->setSavedValue<bool>("fps", g.fps);
	seti("fps-corner", g.fpsCorner);
	m->setSavedValue<bool>("input-log", g.inputLog);
	m->setSavedValue<bool>("buffer-on", g.bufferOn);
	seti("cur-mode", g.curMode);
	seti("cur-stage", g.curStage);
	for (int i = 0; i < kModes; i++) {
		auto p = fmt::format("mode{}-", i);
		m->setSavedValue<bool>(p + "on", g.modes[i].enabled);
		seti(p + "buf", g.modes[i].bufferMs);
		seti(p + "stage", g.modes[i].stage);
	}
	for (int i = 0; i < kStages; i++) {
		auto p = fmt::format("stage{}-", i);
		seti(p + "str", g.stages[i].strength);
		seti(p + "time", g.stages[i].timingMs);
	}
	// Saved values are normally only written when the game exits cleanly. On Android the app
	// is often killed from the background, so write to disk now.
	(void)m->saveData();
}

} // namespace omega
