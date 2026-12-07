#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/cocos/draw_nodes/CCDrawNode.h>
#include <Geode/cocos/touch_dispatcher/CCTouchDispatcher.h>

#include "SpeedControl.hpp"
#include "SpeedPopup.hpp"
#include "ui/Theme.hpp"

using namespace geode::prelude;
using namespace cocos2d;

void registerSpeedHotkeys(PlayLayer* layer);

namespace {
    constexpr char const* DASHBOARD_ID = "batorisanciyt.mite/dashboard";
    constexpr float BUTTON_WIDTH = 86.f;
    constexpr float BUTTON_HEIGHT = 32.f;

    void toggleDashboard() {
        auto director = CCDirector::sharedDirector();
        auto scene = director ? director->getRunningScene() : nullptr;
        if (!scene) return;
        if (auto existing = scene->getChildByID(DASHBOARD_ID)) {
            existing->removeFromParentAndCleanup(true);
            return;
        }
        auto dashboard = SpeedPopup::create();
        if (!dashboard) return;
        dashboard->setID(DASHBOARD_ID);
        dashboard->show();
    }

    class SpeedOpenButton final : public CCLayer {
        bool m_pressed = false;

        bool init() override {
            if (!CCLayer::init()) return false;
            this->setContentSize({BUTTON_WIDTH, BUTTON_HEIGHT});
            auto shape = CCDrawNode::create();
            if (!shape) return false;
            shape->setID("batorisanciyt.mite/open-button-shape");
            auto fill = SpeedUI::Theme::CARD;
            auto edge = SpeedUI::Theme::ACCENT;
            shape->drawRect({0.f, 0.f}, {BUTTON_WIDTH, BUTTON_HEIGHT},
                {fill.r / 255.f, fill.g / 255.f, fill.b / 255.f, 1.f}, 1.f,
                {edge.r / 255.f, edge.g / 255.f, edge.b / 255.f, 1.f});
            this->addChild(shape);
            auto label = CCLabelTTF::create("MITE", "Arial", 14.f);
            if (!label) return false;
            label->setID("batorisanciyt.mite/open-button-label");
            label->setColor(SpeedUI::Theme::ACCENT);
            label->setPosition({BUTTON_WIDTH / 2.f, BUTTON_HEIGHT / 2.f});
            this->addChild(label);
            this->setTouchMode(kCCTouchesOneByOne);
            this->setTouchPriority(-200);
            this->setTouchEnabled(true);
            return true;
        }

        void registerWithTouchDispatcher() override {
            auto director = CCDirector::sharedDirector();
            auto dispatcher = director ? director->getTouchDispatcher() : nullptr;
            if (dispatcher) dispatcher->addTargetedDelegate(this, this->getTouchPriority(), true);
        }

        bool ccTouchBegan(CCTouch* touch, CCEvent*) override {
            if (!touch) return false;
            m_pressed = CCRect{0.f, 0.f, BUTTON_WIDTH, BUTTON_HEIGHT}.containsPoint(
                this->convertToNodeSpace(touch->getLocation()));
            return m_pressed;
        }

        void ccTouchEnded(CCTouch* touch, CCEvent*) override {
            if (!m_pressed || !touch) return;
            m_pressed = false;
            if (CCRect{0.f, 0.f, BUTTON_WIDTH, BUTTON_HEIGHT}.containsPoint(
                this->convertToNodeSpace(touch->getLocation()))) toggleDashboard();
        }

    public:
        static SpeedOpenButton* create(CCPoint position, char const* id) {
            auto button = new SpeedOpenButton();
            if (!button->init()) { delete button; return nullptr; }
            button->autorelease();
            button->setID(id);
            button->setPosition(position);
            return button;
        }
    };

    void addOpenButton(CCNode* layer, CCPoint position, char const* id) {
        if (!layer || layer->getChildByID(id)) return;
        auto button = SpeedOpenButton::create(position, id);
        if (button) layer->addChild(button, 100);
    }
}

class $modify(MiteMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        auto director = CCDirector::sharedDirector();
        if (!director) return true;
        auto size = director->getWinSize();
        addOpenButton(this, {size.width - BUTTON_WIDTH - 18.f, 18.f}, "batorisanciyt.mite/main-menu-button");
        return true;
    }
};

class $modify(MitePauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();
        auto director = CCDirector::sharedDirector();
        if (!director) return;
        auto size = director->getWinSize();
        addOpenButton(this, {size.width - BUTTON_WIDTH - 18.f, size.height - BUTTON_HEIGHT - 12.f}, "batorisanciyt.mite/pause-menu-button");
    }
};

class $modify(MitePlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;
        SpeedControl::setInLevel(true);
        registerSpeedHotkeys(this);
        return true;
    }

    void onQuit() {
        SpeedControl::setInLevel(false);
        if (auto scene = CCDirector::sharedDirector()->getRunningScene()) {
            if (auto panel = scene->getChildByID(DASHBOARD_ID)) panel->removeFromParentAndCleanup(true);
        }
        PlayLayer::onQuit();
    }
};

