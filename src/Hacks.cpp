#include "Hacks.hpp"
#include <Geode/Geode.hpp>
#include <algorithm>

using namespace geode::prelude;

namespace omega {

namespace {
Hacks g;
}

Hacks& hacks() { return g; }

void hacksLoad() {
	auto* m = Mod::get();
	g.noclip = m->getSavedValue<bool>("h-noclip", false);
	g.safeMode = m->getSavedValue<bool>("h-safe", true);
	g.speedPct = std::clamp(m->getSavedValue<int>("h-speed", 100), 10, 300);
	g.autoClick = m->getSavedValue<bool>("h-autoclick", false);
	g.unlockIcons = m->getSavedValue<bool>("h-unlock", false);
	g.hitboxes = m->getSavedValue<bool>("h-hitbox", false);
	g.noShake = m->getSavedValue<bool>("h-noshake", false);
	g.noMirror = m->getSavedValue<bool>("h-nomirror", false);
	g.noDeathFx = m->getSavedValue<bool>("h-nodeathfx", false);
	g.noTrail = m->getSavedValue<bool>("h-notrail", false);
	g.solidWave = m->getSavedValue<bool>("h-solidwave", false);
	g.hideAttempts = m->getSavedValue<bool>("h-hideatt", false);
	g.exactPercent = m->getSavedValue<bool>("h-percent", false);
	g.clickMs = std::clamp(m->getSavedValue<int>("h-clickms", 100), 20, 1000);
}

void hacksSave() {
	auto* m = Mod::get();
	m->setSavedValue<bool>("h-noclip", g.noclip);
	m->setSavedValue<bool>("h-safe", g.safeMode);
	m->setSavedValue<int>("h-speed", g.speedPct);
	m->setSavedValue<bool>("h-autoclick", g.autoClick);
	m->setSavedValue<bool>("h-unlock", g.unlockIcons);
	m->setSavedValue<bool>("h-hitbox", g.hitboxes);
	m->setSavedValue<bool>("h-noshake", g.noShake);
	m->setSavedValue<bool>("h-nomirror", g.noMirror);
	m->setSavedValue<bool>("h-nodeathfx", g.noDeathFx);
	m->setSavedValue<bool>("h-notrail", g.noTrail);
	m->setSavedValue<bool>("h-solidwave", g.solidWave);
	m->setSavedValue<bool>("h-hideatt", g.hideAttempts);
	m->setSavedValue<bool>("h-percent", g.exactPercent);
	m->setSavedValue<int>("h-clickms", g.clickMs);
	(void)m->saveData(); // Android: the app is often killed, don't wait for a clean exit
}

bool cheating() {
	return g.noclip || g.speedPct != 100 || g.autoClick || g.hitboxes || g.noMirror;
}

void applySpeed() {
	auto* d = CCDirector::get();
	if (!d || !d->getScheduler()) return;
	d->getScheduler()->setTimeScale(g.speedPct / 100.f);
}

} // namespace omega
