#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

static std::string overlayID() {
	return "theodore-overlay"_spr;
}

// Returns the overlay of the current level, or nullptr if not playing.
static CCNode* getOverlay() {
	auto pl = PlayLayer::get();
	if (!pl || !pl->m_uiLayer) return nullptr;
	return pl->m_uiLayer->getChildByID(overlayID());
}

// Create the (initially hidden) overlay when a level is set up.
class $modify(TheodorePlayLayer, PlayLayer) {
	void setupHasCompleted() {
		PlayLayer::setupHasCompleted();

		auto sprite = CCSprite::create("theodore.png"_spr);
		if (!sprite) {
			log::error("Could not load theodore.png");
			return;
		}

		auto win = CCDirector::get()->getWinSize();
		// Stretch to fill the whole screen.
		sprite->setScaleX(win.width / sprite->getContentSize().width);
		sprite->setScaleY(win.height / sprite->getContentSize().height);
		sprite->setPosition({win.width / 2.f, win.height / 2.f});
		sprite->setID(overlayID());
		sprite->setVisible(false);
		m_uiLayer->addChild(sprite, 1000);
	}
};

// Show Theodore while jump is held, at the same moments a click sound would
// play. The original function runs first and nothing is changed, so
// gameplay is unaffected.
class $modify(TheodoreButtons, GJBaseGameLayer) {
	void handleButton(bool down, int button, bool isPlayer1) {
		GJBaseGameLayer::handleButton(down, button, isPlayer1);

		// button 1 is jump (2 and 3 are platformer left/right)
		if (button == 1) {
			if (auto overlay = getOverlay()) {
				overlay->setVisible(down);
			}
		}
	}
};
