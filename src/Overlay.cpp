#include "Overlay.hpp"
#include "Log.hpp"
#include "InputBuffer.hpp"
#include "Hacks.hpp"
#include <algorithm>
#include <cmath>

using namespace geode::prelude;

namespace omega {

namespace {
constexpr float kW = 250.f;
constexpr float kH = 215.f;
constexpr float kHeader = 24.f;
constexpr float kRow = 20.f;
constexpr float kFabRadius = 22.f;
constexpr float kFabSize = 40.f;
constexpr int kLogLines = 5;
constexpr char const* kTabNames[6] = {"Tema", "Global", "Nivel", "Extra", "Modos", "Tools"};

constexpr int kPalette[10] = {
	0x2A1245, 0x151515, 0x0B1230, 0x0A0A12, 0x4B2A7A,
	0xB36BFF, 0x4C7DFF, 0x39FF14, 0xFF4DA6, 0xFFFFFF
};

ccColor3B rgb(int v) { return ccc3((v >> 16) & 255, (v >> 8) & 255, v & 255); }

int paletteIndex(int v) {
	for (int i = 0; i < 10; i++) if (kPalette[i] == v) return i;
	return 0;
}

int wrap(int v, int d, int n) { return ((v + d) % n + n) % n; }
} // namespace

Overlay* Overlay::create() {
	auto r = new Overlay();
	if (r && r->init()) {
		r->autorelease();
		return r;
	}
	CC_SAFE_DELETE(r);
	return nullptr;
}

bool Overlay::init() {
	if (!CCLayer::init()) return false;
	this->setTouchEnabled(true);

	m_fab = CCNode::create();
	this->addChild(m_fab, 2);

	m_deck = CCNode::create();
	m_deck->setAnchorPoint({0.f, 1.f});
	m_deck->setVisible(false);
	this->addChild(m_deck, 1);

	m_fpsLabel = CCLabelBMFont::create("", "bigFont.fnt");
	m_fpsLabel->setScale(0.4f);
	m_fpsLabel->setOpacity(200);
	this->addChild(m_fpsLabel, 0);

	placeFps();
	rebuild();
	placeFab();
	refreshSchedule();
	return true;
}

void Overlay::registerWithTouchDispatcher() {
	// Higher priority than gameplay so touches on our UI never reach the game.
	CCTouchDispatcher::get()->addTargetedDelegate(this, -500, true);
}

float Overlay::animDur() const {
	return 0.09f * static_cast<float>(state().anim); // 0 = instant
}

// ---------- layout helpers ----------

void Overlay::addBtn(std::string const& label, float cx, float cy, float w, float h,
	std::function<void()> cb, bool highlight) {
	auto c = themeColors();
	auto spr = extension::CCScale9Sprite::create("square02_001.png");
	spr->setContentSize({w, h});
	spr->setPosition({cx, cy});
	spr->setColor(rgb(highlight ? c.accent : c.button));
	spr->setOpacity(static_cast<GLubyte>(std::min(255, state().opacity + 20)));
	m_deck->addChild(spr, 1);

	auto l = CCLabelBMFont::create(label.c_str(), "bigFont.fnt");
	float sc = 0.4f;
	if (l->getContentSize().width * sc > w - 6.f) sc = (w - 6.f) / l->getContentSize().width;
	l->setScale(sc);
	l->setColor(rgb(highlight ? c.bg : c.text));
	l->setPosition({cx, cy});
	m_deck->addChild(l, 2);

	m_btns.push_back({CCRect(cx - w / 2, cy - h / 2, w, h), std::move(cb)});
}

void Overlay::addLabel(std::string const& text, float x, float y, float maxW, float scale, bool dim) {
	auto c = themeColors();
	auto l = CCLabelBMFont::create(text.c_str(), "bigFont.fnt");
	float sc = scale;
	if (l->getContentSize().width * sc > maxW) sc = maxW / l->getContentSize().width;
	l->setScale(sc);
	l->setAnchorPoint({0.f, 0.5f});
	l->setColor(rgb(c.text));
	l->setOpacity(dim ? 150 : 255);
	l->setPosition({x, y});
	m_deck->addChild(l, 2);
}

void Overlay::stepRow(std::string const& label, std::string const& value, float y,
	std::function<void(int)> change) {
	addLabel(label, 10.f, y, 110.f, 0.4f);
	addBtn("-", 150.f, y, 22.f, 17.f, [change] { change(-1); });
	addBtn(value, 190.f, y, 46.f, 17.f, [] {});
	addBtn("+", 230.f, y, 22.f, 17.f, [change] { change(+1); });
}

void Overlay::toggleRow(std::string const& label, bool on, float y, std::function<void()> flip) {
	addLabel(label, 10.f, y, 140.f, 0.4f);
	addBtn(on ? "ON" : "OFF", 205.f, y, 56.f, 17.f, std::move(flip), on);
}

void Overlay::colorRow(char const* label, int Colors::* field, float y) {
	auto cycle = [this, field](int d) {
		auto& s = state();
		if (s.preset != 4) {
			s.custom = themeColors();
			s.preset = 4;
		}
		s.custom.*field = kPalette[wrap(paletteIndex(s.custom.*field), d, 10)];
		save();
		rebuild();
	};
	addLabel(label, 10.f, y, 110.f, 0.4f);
	addBtn("<", 150.f, y, 22.f, 17.f, [cycle] { cycle(-1); });
	// swatch
	auto sw = extension::CCScale9Sprite::create("square02_001.png");
	sw->setContentSize({46.f, 17.f});
	sw->setPosition({190.f, y});
	sw->setColor(rgb(themeColors().*field));
	m_deck->addChild(sw, 1);
	addBtn(">", 230.f, y, 22.f, 17.f, [cycle] { cycle(+1); });
}

// ---------- tabs ----------

void Overlay::buildTheme(float top) {
	auto& s = state();
	// presets
	for (int i = 0; i < kPresets; i++) {
		int idx = i;
		addBtn(kPresetNames[i], 15.f + 22.f + i * 44.f, top, 42.f, 17.f, [this, idx] {
			auto& st = state();
			if (idx == 4 && st.preset != 4) st.custom = themeColors();
			st.preset = idx;
			save();
			rebuild();
		}, s.preset == i);
	}
	float y = top - kRow;
	stepRow("Transparencia", fmt::format("{}%", s.opacity * 100 / 255), y, [this](int d) {
		auto& st = state();
		st.opacity = std::clamp(st.opacity + d * 15, 60, 255);
		save();
		rebuild();
	});
	y -= kRow;
	stepRow("Escala", fmt::format("{}%", s.scalePct), y, [this](int d) {
		auto& st = state();
		st.scalePct = std::clamp(st.scalePct + d * 10, 50, 150);
		save();
		applyScale();
		clampDeck();
	});
	y -= kRow;
	stepRow("Animacion", std::to_string(s.anim), y, [this](int d) {
		auto& st = state();
		st.anim = std::clamp(st.anim + d, 0, 3);
		save();
		rebuild();
	});
	y -= kRow;
	colorRow("Fondo", &Colors::bg, y);
	y -= kRow;
	colorRow("Acento", &Colors::accent, y);
	y -= kRow;
	colorRow("Botones", &Colors::button, y);
	y -= kRow;
	colorRow("Texto", &Colors::text, y);
}

// Mega Hack style global functions.
void Overlay::buildGlobal(float top) {
	auto& h = hacks();
	toggleRow("Noclip", h.noclip, top, [this] {
		auto& hh = hacks();
		hh.noclip = !hh.noclip;
		hacksSave();
		rebuild();
	});
	stepRow("Velocidad", fmt::format("{:.2f}x", h.speedPct / 100.0), top - kRow, [this](int d) {
		auto& hh = hacks();
		hh.speedPct = std::clamp(hh.speedPct + d * 5, 10, 300);
		applySpeed();
		hacksSave();
		rebuild();
	});
	toggleRow("Safe Mode", h.safeMode, top - 2 * kRow, [this] {
		auto& hh = hacks();
		hh.safeMode = !hh.safeMode;
		hacksSave();
		rebuild();
	});
	toggleRow("Auto-clic", h.autoClick, top - 3 * kRow, [this] {
		auto& hh = hacks();
		hh.autoClick = !hh.autoClick;
		hacksSave();
		rebuild();
	});
	stepRow("Clic cada", fmt::format("{}ms", h.clickMs), top - 4 * kRow, [this](int d) {
		auto& hh = hacks();
		hh.clickMs = std::clamp(hh.clickMs + d * 10, 20, 1000);
		hacksSave();
		rebuild();
	});
	toggleRow("Desbloquear iconos", h.unlockIcons, top - 5 * kRow, [this] {
		auto& hh = hacks();
		hh.unlockIcons = !hh.unlockIcons;
		hacksSave();
		rebuild();
	});
	addLabel(cheating() ? "Trucos activos: SI" : "Trucos activos: NO", 10.f, top - 6.5f * kRow, 230.f, 0.35f);
}

void Overlay::buildLevel(float top) {
	static constexpr struct { char const* name; bool Hacks::* field; } rows[] = {
		{"Ver hitboxes", &Hacks::hitboxes},
		{"Sin temblor", &Hacks::noShake},
		{"Sin modo espejo", &Hacks::noMirror},
		{"Sin efecto de muerte", &Hacks::noDeathFx},
		{"Sin estela", &Hacks::noTrail},
		{"Estela wave solida", &Hacks::solidWave},
		{"Ocultar intentos", &Hacks::hideAttempts},
		{"Porcentaje decimal", &Hacks::exactPercent},
	};
	int i = 0;
	for (auto const& row : rows) {
		auto field = row.field;
		toggleRow(row.name, hacks().*field, top - i++ * kRow, [this, field] {
			hacks().*field = !(hacks().*field);
			hacksSave();
			rebuild();
		});
	}
}

void Overlay::buildExtra(float top) {
	auto& h = hacks();
	stepRow("FPS bypass", h.fpsTarget ? std::to_string(h.fpsTarget) : std::string("OFF"), top, [this](int d) {
		static constexpr int values[] = {0, 60, 90, 120, 144, 165, 240, 360};
		auto& hh = hacks();
		int i = 0;
		while (i < 7 && values[i] < hh.fpsTarget) i++;
		hh.fpsTarget = values[wrap(i, d, 8)];
		applyFps();
		hacksSave();
		rebuild();
	});
	static constexpr struct { char const* name; bool Hacks::* field; } rows[] = {
		{"Frame extrapolation", &Hacks::extrapolate},
		{"Reaparicion rapida", &Hacks::instantRespawn},
		{"Ocultar jugador", &Hacks::hidePlayer},
		{"Ocultar progreso", &Hacks::hideProgress},
		{"Sin aviso de record", &Hacks::noNewBest},
	};
	int i = 1;
	for (auto const& row : rows) {
		auto field = row.field;
		toggleRow(row.name, hacks().*field, top - i++ * kRow, [this, field] {
			hacks().*field = !(hacks().*field);
			hacksSave();
			rebuild();
		});
	}
	addLabel("El FPS real no supera el refresco de la pantalla.", 10.f, top - 6.4f * kRow, 230.f, 0.3f, true);
}

void Overlay::buildModes(float top) {
	auto& s = state();
	auto& p = s.modes[s.curMode];
	toggleRow("Buffer global", s.bufferOn, top, [this] {
		auto& st = state();
		st.bufferOn = !st.bufferOn;
		save();
		rebuild();
	});
	stepRow("Modo", kModeNames[s.curMode], top - kRow, [this](int d) {
		auto& st = state();
		st.curMode = wrap(st.curMode, d, kModes);
		save();
		rebuild();
	});
	if (!modeSupportsBuffer(s.curMode)) {
		addLabel("Este modo no usa buffer de aterrizaje.", 10.f, top - 2.4f * kRow, 230.f, 0.3f, true);
		return;
	}
	toggleRow("Perfil activo", p.enabled, top - 2 * kRow, [this] {
		auto& st = state();
		auto& m = st.modes[st.curMode];
		m.enabled = !m.enabled;
		save();
		rebuild();
	});
	stepRow("Buffer ms", std::to_string(p.bufferMs), top - 3 * kRow, [this](int d) {
		auto& st = state();
		auto& m = st.modes[st.curMode];
		m.bufferMs = std::clamp(m.bufferMs + d * 5, 0, 200);
		save();
		rebuild();
	});
}

void Overlay::buildTools(float top) {
	auto& s = state();
	toggleRow("Contador FPS", s.fps, top, [this] {
		auto& st = state();
		st.fps = !st.fps;
		m_acc = 0.f;
		m_frames = 0;
		save();
		placeFps();
		refreshSchedule();
		rebuild();
	});
	static char const* corners[4] = {"Arr. izq", "Arr. der", "Aba. izq", "Aba. der"};
	stepRow("Posicion FPS", corners[s.fpsCorner], top - kRow, [this](int d) {
		auto& st = state();
		st.fpsCorner = wrap(st.fpsCorner, d, 4);
		save();
		placeFps();
		rebuild();
	});
	toggleRow("Log de inputs", s.inputLog, top - 2 * kRow, [this] {
		auto& st = state();
		st.inputLog = !st.inputLog;
		save();
		rebuild();
	});
	addBtn("Limpiar log", 125.f, top - 3 * kRow, 110.f, 17.f, [this] {
		logClear();
		m_logVer = logVersion();
		refreshLog();
	});
	float y = top - 4.2f * kRow;
	for (int i = 0; i < kLogLines; i++) {
		auto l = CCLabelBMFont::create("", "chatFont.fnt");
		l->setAnchorPoint({0.f, 0.5f});
		l->setScale(0.45f);
		l->setColor(rgb(themeColors().text));
		l->setPosition({10.f, y - i * 14.f});
		m_deck->addChild(l, 2);
		m_logLabels.push_back(l);
	}
	m_logVer = logVersion();
	refreshLog();
}

void Overlay::refreshLog() {
	for (size_t i = 0; i < m_logLabels.size(); i++) {
		if (i < logCount()) {
			auto const& e = logAt(i);
			m_logLabels[i]->setString(fmt::format("{:7.2f}s  P{}  {}{}  btn {}",
				e.t, e.p1 ? 1 : 2, e.down ? "DOWN" : "UP", e.injected ? " (buf)" : "", e.button).c_str());
		} else {
			m_logLabels[i]->setString("");
		}
	}
}

// ---------- build / state ----------

void Overlay::rebuild() {
	m_btns.clear();
	m_logLabels.clear();
	m_deck->removeAllChildren();

	auto c = themeColors();
	auto& s = state();
	float h = m_min ? kHeader : kH;
	m_deck->setContentSize({kW, h});

	auto bg = extension::CCScale9Sprite::create("square02_001.png");
	bg->setContentSize({kW, h});
	bg->setAnchorPoint({0.f, 0.f});
	bg->setPosition({0.f, 0.f});
	bg->setColor(rgb(c.bg));
	bg->setOpacity(static_cast<GLubyte>(s.opacity));
	m_deck->addChild(bg, 0);

	auto hd = extension::CCScale9Sprite::create("square02_001.png");
	hd->setContentSize({kW, kHeader});
	hd->setAnchorPoint({0.f, 0.f});
	hd->setPosition({0.f, h - kHeader});
	hd->setColor(rgb(c.accent));
	hd->setOpacity(static_cast<GLubyte>(std::min(255, s.opacity)));
	m_deck->addChild(hd, 0);

	auto title = CCLabelBMFont::create("Omega Dynamic", "goldFont.fnt");
	title->setScale(0.45f);
	title->setAnchorPoint({0.f, 0.5f});
	title->setPosition({8.f, h - kHeader / 2});
	m_deck->addChild(title, 2);

	addBtn(m_min ? "+" : "-", kW - 50.f, h - kHeader / 2, 20.f, 18.f, [this] {
		m_min = !m_min;
		rebuild();
		clampDeck();
		refreshSchedule();
	});
	addBtn("X", kW - 22.f, h - kHeader / 2, 20.f, 18.f, [this] { setOpen(false); });

	if (!m_min) {
		float tabY = h - kHeader - 14.f;
		for (int i = 0; i < 6; i++) {
			int idx = i;
			addBtn(kTabNames[i], 25.f + i * 40.f, tabY, 38.f, 17.f, [this, idx] {
				m_tab = idx;
				rebuild();
				refreshSchedule();
			}, m_tab == i);
		}
		float top = tabY - 26.f;
		switch (m_tab) {
			case 0: buildTheme(top); break;
			case 1: buildGlobal(top); break;
			case 2: buildLevel(top); break;
			case 3: buildExtra(top); break;
			case 4: buildModes(top); break;
			default: buildTools(top); break;
		}
	}

	// Floating button = the mod logo (resources/logo.png, copied from the repo's logo.png at
	// build time). If the texture cannot be loaded, draw a plain accent square with "OD".
	m_fab->removeAllChildren();
	if (auto logo = CCSprite::create("logo.png"_spr)) {
		logo->setScale(kFabSize / logo->getContentSize().width);
		m_fab->addChild(logo);
	} else {
		auto base = extension::CCScale9Sprite::create("square02_001.png");
		base->setContentSize({kFabSize, kFabSize});
		base->setColor(rgb(c.accent));
		m_fab->addChild(base);
		auto l = CCLabelBMFont::create("OD", "bigFont.fnt");
		l->setScale(0.5f);
		l->setColor(rgb(c.bg));
		m_fab->addChild(l, 1);
	}

	m_fpsLabel->setColor(rgb(c.text));
	applyScale();
}

void Overlay::applyScale() {
	m_deck->setScale(state().scalePct / 100.f);
}

void Overlay::placeFab() {
	auto win = CCDirector::get()->getWinSize();
	auto& s = state();
	if (s.fabX < 0 || s.fabY < 0) {
		s.fabX = win.width - 28.0;
		s.fabY = win.height - 70.0;
	}
	s.fabX = std::clamp(s.fabX, (double)kFabRadius, (double)(win.width - kFabRadius));
	s.fabY = std::clamp(s.fabY, (double)kFabRadius, (double)(win.height - kFabRadius));
	m_fab->setPosition({(float)s.fabX, (float)s.fabY});
}

void Overlay::clampDeck() {
	auto win = CCDirector::get()->getWinSize();
	auto& s = state();
	float sc = s.scalePct / 100.f;
	float w = kW * sc;
	float h = m_deck->getContentSize().height * sc;
	if (s.deckX < 0 || s.deckY < 0) {
		s.deckX = win.width - w - 50.f;
		s.deckY = win.height - 10.f;
	}
	s.deckX = std::clamp(s.deckX, 0.0, (double)std::max(0.f, win.width - w));
	s.deckY = std::clamp(s.deckY, (double)std::min(h, win.height), (double)win.height);
	m_deck->setPosition({(float)s.deckX, (float)s.deckY});
}

void Overlay::placeFps() {
	auto win = CCDirector::get()->getWinSize();
	int c = state().fpsCorner;
	float m = 6.f;
	m_fpsLabel->setAnchorPoint({(c % 2 == 0) ? 0.f : 1.f, (c < 2) ? 1.f : 0.f});
	m_fpsLabel->setPosition({(c % 2 == 0) ? m : win.width - m, (c < 2) ? win.height - m : m});
	m_fpsLabel->setVisible(state().fps);
	if (!state().fps) m_fpsLabel->setString("");
}

void Overlay::setOpen(bool open) {
	if (open == m_open) return;
	m_open = open;
	m_deck->stopAllActions();
	float sc = state().scalePct / 100.f;
	float d = animDur();
	if (open) {
		clampDeck();
		m_deck->setVisible(true);
		if (d > 0.f) {
			m_deck->setScale(0.f);
			m_deck->runAction(CCEaseBackOut::create(CCScaleTo::create(d, sc)));
		} else {
			m_deck->setScale(sc);
		}
	} else {
		if (d > 0.f) {
			m_deck->runAction(CCSequence::create(
				CCEaseSineIn::create(CCScaleTo::create(d, 0.f)),
				CCHide::create(),
				nullptr));
		} else {
			m_deck->setVisible(false);
		}
	}
	refreshSchedule();
}

void Overlay::refreshSchedule() {
	bool want = state().fps || (m_open && !m_min && m_tab == 5);
	if (want && !m_updating) {
		this->scheduleUpdate();
		m_updating = true;
	} else if (!want && m_updating) {
		this->unscheduleUpdate();
		m_updating = false;
	}
}

void Overlay::update(float dt) {
	if (state().fps) {
		m_acc += dt;
		m_frames++;
		if (m_acc >= 0.5f) {
			int f = static_cast<int>(std::lround(m_frames / m_acc));
			m_fpsLabel->setString(fmt::format("{} FPS", f).c_str());
			m_acc = 0.f;
			m_frames = 0;
		}
	}
	if (m_open && !m_min && m_tab == 5 && logVersion() != m_logVer) {
		m_logVer = logVersion();
		refreshLog();
	}
}

// ---------- touch ----------

bool Overlay::ccTouchBegan(CCTouch* t, CCEvent*) {
	auto p = this->convertToNodeSpace(t->getLocation());
	m_moved = false;
	m_startP = p;
	m_hit = -1;

	if (m_open && m_deck->isVisible()) {
		auto local = m_deck->convertToNodeSpace(t->getLocation());
		auto size = m_deck->getContentSize();
		if (CCRect(0, 0, size.width, size.height).containsPoint(local)) {
			for (size_t i = 0; i < m_btns.size(); i++) {
				if (m_btns[i].rect.containsPoint(local)) {
					m_hit = static_cast<int>(i);
					m_grab = Grab::Button;
					return true;
				}
			}
			if (local.y > size.height - kHeader) {
				m_grab = Grab::Header;
				m_offset = m_deck->getPosition() - p;
			} else {
				m_grab = Grab::Swallow;
			}
			return true;
		}
	}
	if (ccpDistance(p, m_fab->getPosition()) <= kFabRadius) {
		m_grab = Grab::Fab;
		m_offset = m_fab->getPosition() - p;
		return true;
	}
	m_grab = Grab::None;
	return false; // not ours: let the game have it
}

void Overlay::ccTouchMoved(CCTouch* t, CCEvent*) {
	auto p = this->convertToNodeSpace(t->getLocation());
	if (ccpDistance(p, m_startP) > 8.f) m_moved = true;
	if (!m_moved) return;
	if (m_grab == Grab::Fab) {
		state().fabX = p.x + m_offset.x;
		state().fabY = p.y + m_offset.y;
		placeFab();
	} else if (m_grab == Grab::Header) {
		state().deckX = p.x + m_offset.x;
		state().deckY = p.y + m_offset.y;
		clampDeck();
	}
}

void Overlay::ccTouchEnded(CCTouch* t, CCEvent*) {
	auto grab = m_grab;
	m_grab = Grab::None;
	if (grab == Grab::Fab) {
		if (!m_moved) setOpen(!m_open);
		else save();
	} else if (grab == Grab::Header) {
		if (m_moved) save();
	} else if (grab == Grab::Button && m_hit >= 0 && m_hit < static_cast<int>(m_btns.size())) {
		auto local = m_deck->convertToNodeSpace(t->getLocation());
		if (m_btns[m_hit].rect.containsPoint(local)) {
			auto cb = m_btns[m_hit].cb; // copy: callbacks may rebuild() and clear m_btns
			m_hit = -1;
			cb();
		}
	}
}

void Overlay::ccTouchCancelled(CCTouch*, CCEvent*) {
	m_grab = Grab::None;
	m_hit = -1;
}

} // namespace omega
