#pragma once
#include <Geode/Geode.hpp>
#include <functional>
#include <vector>
#include "Settings.hpp"

namespace omega {

class Overlay : public cocos2d::CCLayer {
public:
	static Overlay* create();

protected:
	bool init() override;
	void update(float dt) override;
	void registerWithTouchDispatcher() override;
	bool ccTouchBegan(cocos2d::CCTouch* t, cocos2d::CCEvent* e) override;
	void ccTouchMoved(cocos2d::CCTouch* t, cocos2d::CCEvent* e) override;
	void ccTouchEnded(cocos2d::CCTouch* t, cocos2d::CCEvent* e) override;
	void ccTouchCancelled(cocos2d::CCTouch* t, cocos2d::CCEvent* e) override;

private:
	struct Btn {
		cocos2d::CCRect rect; // deck-local coords
		std::function<void()> cb;
	};
	enum class Grab { None, Fab, Header, Button, Swallow };

	// build
	void rebuild();
	void buildTheme(float top);
	void buildGlobal(float top);
	void buildLevel(float top);
	void buildExtra(float top);
	void buildModes(float top);
	void buildTools(float top);
	void addBtn(std::string const& label, float cx, float cy, float w, float h,
		std::function<void()> cb, bool highlight = false);
	void addLabel(std::string const& text, float x, float y, float maxW, float scale, bool dim = false);
	void stepRow(std::string const& label, std::string const& value, float y, std::function<void(int)> change);
	void toggleRow(std::string const& label, bool on, float y, std::function<void()> flip);
	void colorRow(char const* label, int Colors::* field, float y);

	// behaviour
	void setOpen(bool open);
	void applyScale();
	void placeFab();
	void placeFps();
	void clampDeck();
	void refreshSchedule();
	void refreshLog();
	float animDur() const;

	cocos2d::CCNode* m_fab = nullptr;
	cocos2d::CCNode* m_deck = nullptr;
	cocos2d::CCLabelBMFont* m_fpsLabel = nullptr;
	std::vector<Btn> m_btns;
	std::vector<cocos2d::CCLabelBMFont*> m_logLabels;

	bool m_open = false;
	bool m_min = false;
	bool m_updating = false;
	int m_tab = 0;

	Grab m_grab = Grab::None;
	int m_hit = -1;
	bool m_moved = false;
	cocos2d::CCPoint m_startP, m_offset;

	float m_acc = 0.f;
	int m_frames = 0;
	unsigned m_logVer = 0;
};

} // namespace omega
