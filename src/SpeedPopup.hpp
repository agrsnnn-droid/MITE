#pragma once

#include <Geode/Geode.hpp>
#include <vector>

class SpeedPopup final : public cocos2d::CCLayer {
    struct HitRegion {
        cocos2d::CCRect bounds;
        int action;
        float value;
    };

    cocos2d::CCNode* m_canvas = nullptr;
    std::vector<HitRegion> m_regions;
    float m_scale = 1.f;
    int m_screen = 0;

    bool init() override;
    void build();
    void buildRail();
    void buildOverview();
    void buildSpeed();
    void buildHitboxes();
    void buildMusic();
    void buildAppearance();
    void buildQuickPanel();
    void addLabel(std::string const& text, float x, float y, float size, cocos2d::ccColor3B color, char const* id);
    void addButton(std::string const& text, float x, float y, float w, float h, char const* id, int action, float value = 0.f, bool active = false);
    void addBlock(float x, float y, float w, float h, cocos2d::ccColor4F fill, cocos2d::ccColor4F border, char const* id);
    void activate(int action, float value);
    void registerWithTouchDispatcher() override;
    bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
    void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;

public:
    static SpeedPopup* create();
    void show();
};
