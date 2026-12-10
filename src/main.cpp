#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/GameManager.hpp>
#include <algorithm>
#include <cmath>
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

// Frame extrapolation: draws a node slightly ahead of its last physics position, then puts it
// back before the next physics step. Qualified CCNode calls so game state is never touched.
struct Extrapolated {
	CCPoint last, vel, real;
	float elapsed = 0.f;
	bool seen = false, moved = false;

	void apply(CCNode* node, float dt, float extra) {
		if (!node) return;
		auto pos = node->getPosition();
		elapsed += dt;
		if (!seen) {
			seen = true;
			last = pos;
			elapsed = 0.f;
			return;
		}
		if (pos.x != last.x || pos.y != last.y) {
			auto d = pos - last;
			// Big jumps are teleports or resets, not movement.
			bool jump = std::abs(d.x) > 60.f || std::abs(d.y) > 60.f;
			vel = (jump || elapsed <= 0.f) ? CCPoint{0.f, 0.f} : d * (1.f / elapsed);
			last = pos;
			elapsed = 0.f;
		} else if (elapsed > 0.05f) {
			vel = CCPoint(0.f, 0.f); // standing still
		}
		real = pos;
		node->CCNode::setPosition(pos + vel * extra);
		moved = true;
	}

	void restore(CCNode* node) {
		if (node && moved) node->CCNode::setPosition(real);
		moved = false;
	}
};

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
		omega::applyFps();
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
		float deadTime = 0.f;
		bool hidPlayer = false;
		bool hidProgress = false;
		Extrapolated exCamera, exP1, exP2;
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

		// Only restore what we hid ourselves.
		if (h.hidePlayer || f->hidPlayer) {
			for (auto p : {m_player1, m_player2}) {
				if (p) p->setOpacity(h.hidePlayer ? 0 : 255);
			}
			f->hidPlayer = h.hidePlayer;
		}
		if (h.hideProgress || f->hidProgress) {
			if (m_progressBar && m_progressBar->getParent()) m_progressBar->getParent()->setVisible(!h.hideProgress);
			if (m_percentageLabel) m_percentageLabel->setVisible(!h.hideProgress);
			f->hidProgress = h.hideProgress;
		}

		// Attach to the scene itself (not to PlayLayer/UILayer): screen-space, above everything.
		if (!m_fields->attached) {
			if (auto scene = this->getParent()) {
				attachOverlay(scene, "level");
				m_fields->attached = true;
			}
		}

		if (!m_player1) return;
		respawn(dt);
		autoClick(dt);
		auto action = omega::bufferOnFrame(
			m_player1->m_isOnGround, m_player1->m_isDead, modeOf(m_player1));
		if (action != omega::BufferAction::None) press(action == omega::BufferAction::Press);

		if (h.extrapolate && m_player1 && !m_player1->m_isDead) {
			float extra = std::clamp(static_cast<float>(m_extraDelta), 0.f, 1.f / 240.f);
			f->exCamera.apply(m_objectLayer, dt, extra);
			f->exP1.apply(m_player1, dt, extra);
			f->exP2.apply(m_player2, dt, extra);
		}
	}

	void respawn(float dt) {
		auto f = m_fields.self();
		if (!omega::hacks().instantRespawn || !m_player1->m_isDead) {
			f->deadTime = 0.f;
			return;
		}
		f->deadTime += dt;
		if (f->deadTime >= 0.05f) this->resetLevel();
	}

	// Undo the visual offsets before the game simulates the next step.
	void restoreExtrapolation() {
		auto f = m_fields.self();
		f->exCamera.restore(m_objectLayer);
		f->exP1.restore(m_player1);
		f->exP2.restore(m_player2);
	}

	void showNewBest(bool newReward, int orbs, int diamonds, bool demonKey, bool noRetry, bool noTitle) {
		if (omega::hacks().noNewBest) return;
		PlayLayer::showNewBest(newReward, orbs, diamonds, demonKey, noRetry, noTitle);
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
		omega::applyFps();
		return true;
	}

	void resetLevel() {
		PlayLayer::resetLevel();
		omega::bufferReset(); // death / restart: drop any pending press
		if (m_fields->autoDown) press(false);
		m_fields->autoDown = false;
		m_fields->autoTime = 0.f;
		m_fields->tainted = false;
		m_fields->deadTime = 0.f;
		m_fields->exCamera = {};
		m_fields->exP1 = {};
		m_fields->exP2 = {};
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

class $modify(OmegaUpdateLayer, GJBaseGameLayer) {
	void update(float dt) {
		auto play = PlayLayer::get();
		if (play && static_cast<GJBaseGameLayer*>(play) == this) {
			static_cast<OmegaPlayLayer*>(play)->restoreExtrapolation();
		}
		GJBaseGameLayer::update(dt);
	}
};
