#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/GameManager.hpp>
#include "Overlay.hpp"
#include "Settings.hpp"
#include "Hacks.hpp"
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

// Adds the overlay (button + deck) to a parent plus a 3 s banner showing the mod ran.
void attachOverlay(CCNode* parent, char const* where) {
	if (!parent) return;
	auto id = "omega-overlay"_spr;
	if (parent->getChildByID(id)) return;

	auto overlay = omega::Overlay::create();
	if (!overlay) {
		log::error("Omega Dynamic: overlay creation failed ({})", where);
		return;
	}
	overlay->setID(id);
	parent->addChild(overlay, 10000);

	auto win = CCDirector::get()->getWinSize();
	auto text = fmt::format("Omega Dynamic {} ({})", Mod::get()->getVersion().toVString(), where);
	auto banner = CCLabelBMFont::create(text.c_str(), "bigFont.fnt");
	banner->setScale(0.4f);
	banner->setPosition({win.width / 2, win.height - 14.f});
	banner->runAction(CCSequence::create(
		CCDelayTime::create(3.f),
		CCFadeOut::create(0.5f),
		CCRemoveSelf::create(),
		nullptr));
	parent->addChild(banner, 10001);

	log::info("Omega Dynamic: overlay attached to {} (win {}x{})", where, win.width, win.height);
}
}

$on_mod(Loaded) {
	omega::load();
	omega::hacksLoad();
	log::info("Omega Dynamic v{} loaded", Mod::get()->getVersion().toVString());
}

class $modify(OmegaMenuLayer, MenuLayer) {
	bool init() {
		if (!MenuLayer::init()) return false;
		omega::applySpeed(); // scheduler exists by now
		attachOverlay(this, "menu");
		return true;
	}
};

// Logs real input and feeds the landing buffer. Real input is always forwarded unchanged.
class $modify(OmegaBaseGameLayer, GJBaseGameLayer) {
	void shakeCamera(float duration, float strength, float interval) {
		if (omega::hacks().noShake) return;
		GJBaseGameLayer::shakeCamera(duration, strength, interval);
	}

	void toggleFlipped(bool flip, bool noEffects) {
		if (flip && omega::hacks().noMirror) return;
		GJBaseGameLayer::toggleFlipped(flip, noEffects);
	}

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
	struct Fields {
		bool attached = false;
		bool tainted = false;    // cheats were active at some point of this attempt
		bool autoDown = false;
		float autoTime = 0.f;
		bool drewHitboxes = false;
	};

	void press(bool down) {
		omega::logPush(down, 1, true, true);
		g_injecting = true;
		this->handleButton(down, 1, true);
		g_injecting = false;
	}

	void autoClick(float dt) {
		auto& h = omega::hacks();
		auto f = m_fields.self();
		if (!h.autoClick || m_player1->m_isDead) {
			if (f->autoDown) press(false);
			f->autoDown = false;
			f->autoTime = 0.f;
			return;
		}
		f->autoTime += dt;
		if (f->autoTime * 1000.f < h.clickMs) return;
		f->autoTime = 0.f;
		f->autoDown = !f->autoDown;
		press(f->autoDown);
	}

	void postUpdate(float dt) {
		PlayLayer::postUpdate(dt);
		auto& h = omega::hacks();
		auto f = m_fields.self();
		if (omega::cheating()) f->tainted = true;

		if (h.hitboxes && m_debugDrawNode) {
			bool was = m_isDebugDrawEnabled;
			m_isDebugDrawEnabled = true;
			m_debugDrawNode->setVisible(true);
			this->updateDebugDraw();
			m_isDebugDrawEnabled = was;
			f->drewHitboxes = true;
		} else if (f->drewHitboxes && m_debugDrawNode) {
			m_debugDrawNode->clear();
			m_debugDrawNode->setVisible(m_isDebugDrawEnabled);
			f->drewHitboxes = false;
		}

		for (auto p : {m_player1, m_player2}) {
			if (!p) continue;
			if (h.noTrail && p->m_regularTrail) p->m_regularTrail->setVisible(false);
			if (h.solidWave && p->m_waveTrail) p->m_waveTrail->m_isSolid = true;
		}
		if (m_attemptLabel && h.hideAttempts) m_attemptLabel->setVisible(false);
	}

	void updateProgressbar() {
		PlayLayer::updateProgressbar();
		if (omega::hacks().exactPercent && m_percentageLabel) {
			m_percentageLabel->setString(fmt::format("{:.2f}%", this->getCurrentPercent()).c_str());
		}
	};

	// GD 2.2091 signature: init(GJGameLevel*, bool dontCreateObjects)
	bool init(GJGameLevel* level, bool dontCreateObjects) {
		if (!PlayLayer::init(level, dontCreateObjects)) return false;
		omega::logReset();
		omega::bufferReset();
		omega::applySpeed();
		return true;
	}

	void resetLevel() {
		PlayLayer::resetLevel();
		omega::bufferReset(); // death / restart: drop any pending press
		if (m_fields->autoDown) press(false);
		m_fields->autoDown = false;
		m_fields->autoTime = 0.f;
		m_fields->tainted = false;
	}

	// Noclip: ignore deaths, except the anti-cheat spike (so it behaves like normal noclip tools).
	void destroyPlayer(PlayerObject* player, GameObject* object) {
		if (omega::hacks().noclip && object != m_anticheatSpike) return;
		PlayLayer::destroyPlayer(player, object);
	}

	// Safe Mode: do not let a level be completed while cheats are active.
	void levelComplete() {
		if (omega::hacks().safeMode && (m_fields->tainted || omega::cheating())) {
			FLAlertLayer::create(
				"Omega Dynamic",
				"Safe Mode: no se puede completar un intento en el que usaste trucos.",
				"OK")->show();
			this->resetLevel();
			return;
		}
		PlayLayer::levelComplete();
	}

	void update(float dt) {
		PlayLayer::update(dt);

		// Attach to the scene itself (not to PlayLayer/UILayer): screen-space, above everything.
		if (!m_fields->attached) {
			if (auto scene = this->getParent()) {
				attachOverlay(scene, "level");
				m_fields->attached = true;
			}
		}

		if (!m_player1) return;
		autoClick(dt);
		auto action = omega::bufferOnFrame(
			m_player1->m_isOnGround, m_player1->m_isDead, modeOf(m_player1));
		if (action == omega::BufferAction::None) return;
		bool down = action == omega::BufferAction::Press;
		press(down);
	}
};

class $modify(OmegaPlayerObject, PlayerObject) {
	void playDeathEffect() {
		if (omega::hacks().noDeathFx) return;
		PlayerObject::playDeathEffect();
	}
};

// Cosmetic only: shows every icon and color as unlocked while the option is on.
class $modify(OmegaGameManager, GameManager) {
	bool isIconUnlocked(int id, IconType type) {
		return omega::hacks().unlockIcons || GameManager::isIconUnlocked(id, type);
	}
	bool isColorUnlocked(int id, UnlockType type) {
		return omega::hacks().unlockIcons || GameManager::isColorUnlocked(id, type);
	}
};
