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
}

void hacksSave() {
	auto* m = Mod::get();
	m->setSavedValue<bool>("h-noclip", g.noclip);
	m->setSavedValue<bool>("h-safe", g.safeMode);
	m->setSavedValue<int>("h-speed", g.speedPct);
	(void)m->saveData(); // Android: the app is often killed, don't wait for a clean exit
}

bool cheating() {
	return g.noclip || g.speedPct != 100;
}

void applySpeed() {
	auto* d = CCDirector::get();
	if (!d || !d->getScheduler()) return;
	d->getScheduler()->setTimeScale(g.speedPct / 100.f);
}

} // namespace omega
