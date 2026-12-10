#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include "Overlay.hpp"
#include "Settings.hpp"
#include "Log.hpp"

using namespace geode::prelude;

$on_mod(Loaded) {
	omega::load();
	log::info("Omega Dynamic v{} loaded", Mod::get()->getVersion().toVString());
}

// Input log only: records the event and always forwards to the original. Never alters input.
class $modify(OmegaBaseGameLayer, GJBaseGameLayer) {
	void handleButton(bool down, int button, bool isPlayer1) {
		omega::logPush(down, button, isPlayer1);
		GJBaseGameLayer::handleButton(down, button, isPlayer1);
	}
};

class $modify(OmegaPlayLayer, PlayLayer) {
	bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
		if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;
		omega::logReset();
		if (auto overlay = omega::Overlay::create()) {
			this->addChild(overlay, 1000);
		}
		return true;
	}
};
