#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include "Overlay.hpp"
#include "Settings.hpp"
#include "Log.hpp"
#include "InputBuffer.hpp"

using namespace geode::prelude;

namespace {
// Our own injected events must not be recorded as real input or re-enter the buffer.
bool g_injecting = false;

// 0 Cube, 1 Ship, 2 Ball, 3 UFO, 4 Wave, 5 Robot, 6 Spider, 7 Swing
int modeOf(PlayerObject* p) {
	if (p->m_isShip) return 1;
	if (p->m_isBird) return 3;
	if (p->m_isBall) return 2;
	if (p->m_isDart) return 4;
	if (p->m_isRobot) return 5;
	if (p->m_isSpider) return 6;
	if (p->m_isSwing) return 7;
	return 0;
}
}

$on_mod(Loaded) {
	omega::load();
	log::info("Omega Dynamic v{} loaded", Mod::get()->getVersion().toVString());
}

// Logs real input and feeds the landing buffer. Real input is always forwarded unchanged.
class $modify(OmegaBaseGameLayer, GJBaseGameLayer) {
	void handleButton(bool down, int button, bool isPlayer1) {
		if (g_injecting) {
			GJBaseGameLayer::handleButton(down, button, isPlayer1);
			return;
		}
		omega::logPush(down, button, isPlayer1, false);
		GJBaseGameLayer::handleButton(down, button, isPlayer1);
		if (isPlayer1 && button == 1 && m_player1) {
			omega::bufferOnButton(down, !m_player1->m_isOnGround, modeOf(m_player1));
		}
	}
};

class $modify(OmegaPlayLayer, PlayLayer) {
	// GD 2.2091 signature: init(GJGameLevel*, bool dontCreateObjects)
	bool init(GJGameLevel* level, bool dontCreateObjects) {
		if (!PlayLayer::init(level, dontCreateObjects)) return false;
		omega::logReset();
		omega::bufferReset();
		if (auto overlay = omega::Overlay::create()) {
			this->addChild(overlay, 1000);
		}
		return true;
	}

	void resetLevel() {
		PlayLayer::resetLevel();
		omega::bufferReset(); // death / restart: drop any pending press
	}

	void update(float dt) {
		PlayLayer::update(dt);
		if (!m_player1) return;
		auto action = omega::bufferOnFrame(
			m_player1->m_isOnGround, m_player1->m_isDead, modeOf(m_player1));
		if (action == omega::BufferAction::None) return;
		bool down = action == omega::BufferAction::Press;
		omega::logPush(down, 1, true, true);
		g_injecting = true;
		this->handleButton(down, 1, true);
		g_injecting = false;
	}
};
