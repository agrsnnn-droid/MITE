#include "SpeedPopup.hpp"
#include "SpeedControl.hpp"
#include "ui/Theme.hpp"

#include <algorithm>
#include <cstdint>
#include <Geode/cocos/draw_nodes/CCDrawNode.h>
#include <Geode/cocos/touch_dispatcher/CCTouchDispatcher.h>

using namespace geode::prelude;
using namespace cocos2d;

namespace {
    constexpr float WIDTH = 1020.f;
    constexpr float HEIGHT = 580.f;
    constexpr int CLOSE = 0;
    constexpr int SCREEN = 1;
    constexpr int SPEED_DOWN = 10;
    constexpr int SPEED_UP = 11;
    constexpr int SPEED_RESET = 12;
    constexpr int SPEED_TOGGLE = 13;
    constexpr int INDICATOR_TOGGLE = 14;
    constexpr int MUSIC_PITCH_TOGGLE = 15;
    constexpr int HITBOX_PLAYER = 20;
    constexpr int HITBOX_HAZARD = 21;
    constexpr int HITBOX_GROUND = 22;
    constexpr int HITBOX_DEATH = 23;
    constexpr int HITBOX_COLOR = 24;
    constexpr int HITBOX_OPACITY = 25;
    constexpr int HITBOX_THICKNESS = 26;
    constexpr int MUSIC_TOGGLE = 30;
    constexpr int MUSIC_LOOP = 31;
    constexpr int MUSIC_TRACK = 32;
    constexpr int MOTION = 40;
    constexpr int UI_SCALE = 41;
    constexpr int STARTUP = 42;
    constexpr int COMPACT = 43;

    bool settingBool(char const* key) {
        return Mod::get()->getSettingValue<bool>(key);
    }

    int settingInt(char const* key) {
        return static_cast<int>(Mod::get()->getSettingValue<int64_t>(key));
    }

    void setBool(char const* key, bool value) {
        Mod::get()->setSettingValue<bool>(key, value);
    }

    void setInt(char const* key, int value) {
        Mod::get()->setSettingValue<int64_t>(key, static_cast<int64_t>(value));
    }

    ccColor4F rgba(ccColor3B c, float alpha = 1.f) {
        return {c.r / 255.f, c.g / 255.f, c.b / 255.f, alpha};
    }

    ccColor3B hitboxColor(int index) {
        static constexpr ccColor3B colors[] = {
            SpeedUI::Theme::ACCENT, {0xFF, 0x5C, 0x6C}, {0x42, 0xD6, 0x91},
            {0xF5, 0xD5, 0x4F}, {0xB9, 0x7B, 0xFF}, {0xFF, 0x9E, 0x4A}
        };
        return colors[std::clamp(index, 0, 5)];
    }
}

SpeedPopup* SpeedPopup::create() {
    auto ret = new SpeedPopup();
    if (!ret->init()) { delete ret; return nullptr; }
    ret->autorelease();
    return ret;
}

bool SpeedPopup::init() {
    if (!CCLayer::init()) return false;
    auto director = CCDirector::sharedDirector();
    if (!director) return false;
    auto size = director->getWinSize();
    auto dim = CCLayerColor::create({0x02, 0x05, 0x10, 0xCC}, size.width, size.height);
    if (!dim) return false;
    dim->setID("batorisanciyt.mite/dimmer");
    this->addChild(dim);
    m_scale = std::min((size.width - 24.f) / WIDTH, (size.height - 24.f) / HEIGHT);
    m_canvas = CCNode::create();
    if (!m_canvas) return false;
    m_canvas->setID("batorisanciyt.mite/dashboard-canvas");
    m_canvas->setContentSize({WIDTH, HEIGHT});
    m_canvas->setAnchorPoint({0.5f, 0.5f});
    m_canvas->setPosition({size.width / 2.f, size.height / 2.f});
    m_canvas->setScale(m_scale);
    this->addChild(m_canvas, 1);
    this->build();
    return true;
}

void SpeedPopup::show() {
    auto director = CCDirector::sharedDirector();
    auto scene = director ? director->getRunningScene() : nullptr;
    if (!scene) return;
    this->setTouchMode(kCCTouchesOneByOne);
    this->setTouchPriority(-500);
    this->setTouchEnabled(true);
    scene->addChild(this, 100000);
}

void SpeedPopup::registerWithTouchDispatcher() {
    auto director = CCDirector::sharedDirector();
    auto dispatcher = director ? director->getTouchDispatcher() : nullptr;
    if (dispatcher) dispatcher->addTargetedDelegate(this, this->getTouchPriority(), true);
}

bool SpeedPopup::ccTouchBegan(CCTouch*, CCEvent*) { return true; }

void SpeedPopup::ccTouchEnded(CCTouch* touch, CCEvent*) {
    if (!touch || !m_canvas) return;
    auto point = m_canvas->convertToNodeSpace(touch->getLocation());
    for (auto const& region : m_regions) {
        if (region.bounds.containsPoint(point)) {
            this->activate(region.action, region.value);
            return;
        }
    }
    if (point.x < 0.f || point.y < 0.f || point.x > WIDTH || point.y > HEIGHT) {
        this->removeFromParentAndCleanup(true);
    }
}

void SpeedPopup::build() {
    m_regions.clear();
    m_canvas->removeAllChildrenWithCleanup(true);
    auto frame = CCDrawNode::create();
    if (!frame) return;
    frame->setID("batorisanciyt.mite/frame");
    frame->drawRect({0.f, 0.f}, {WIDTH, HEIGHT}, rgba(SpeedUI::Theme::BG), 1.f, rgba(SpeedUI::Theme::BORDER));
    m_canvas->addChild(frame);
    this->addBlock(0.f, 0.f, 64.f, HEIGHT, rgba(SpeedUI::Theme::RAIL), rgba(SpeedUI::Theme::BORDER), "rail");
    this->addBlock(64.f, 0.f, 190.f, HEIGHT, rgba(SpeedUI::Theme::PANEL), rgba(SpeedUI::Theme::BORDER), "sidebar");
    this->addBlock(254.f, 0.f, 518.f, HEIGHT, rgba(SpeedUI::Theme::BG), rgba(SpeedUI::Theme::BORDER), "workspace");
    this->addBlock(772.f, 0.f, 248.f, HEIGHT, rgba(SpeedUI::Theme::PANEL), rgba(SpeedUI::Theme::BORDER), "quick-panel");
    this->buildRail();
    switch (m_screen) {
        case 0: this->buildOverview(); break;
        case 1: this->buildSpeed(); break;
        case 2: this->buildHitboxes(); break;
        case 3: this->buildMusic(); break;
        default: this->buildAppearance(); break;
    }
    this->buildQuickPanel();
}

void SpeedPopup::addBlock(float x, float y, float w, float h, ccColor4F fill, ccColor4F border, char const* id) {
    auto node = CCDrawNode::create();
    if (!node) return;
    node->setID(std::string("batorisanciyt.mite/") + id);
    node->drawRect({x, y}, {x + w, y + h}, fill, 1.f, border);
    m_canvas->addChild(node);
}

void SpeedPopup::addLabel(std::string const& text, float x, float y, float size, ccColor3B color, char const* id) {
    auto label = CCLabelTTF::create(text.c_str(), "Arial", size);
    if (!label) return;
    label->setID(std::string("batorisanciyt.mite/") + id);
    label->setAnchorPoint({0.f, 0.5f});
    label->setColor(color);
    label->setPosition({x, y});
    m_canvas->addChild(label, 3);
}

void SpeedPopup::addButton(std::string const& text, float x, float y, float w, float h, char const* id, int action, float value, bool active) {
    auto color = active ? SpeedUI::Theme::ACCENT2 : SpeedUI::Theme::CARD;
    this->addBlock(x, y, w, h, rgba(color), rgba(active ? SpeedUI::Theme::ACCENT : SpeedUI::Theme::BORDER), id);
    this->addLabel(text, x + 10.f, y + h / 2.f, 13.f, active ? SpeedUI::Theme::ON_ACC : SpeedUI::Theme::TEXT, (std::string(id) + "-label").c_str());
    m_regions.push_back({{x, y, w, h}, action, value});
}

void SpeedPopup::buildRail() {
    static constexpr char const* labels[] = {"M", "O", "S", "H", "♪", "A"};
    static constexpr char const* ids[] = {"brand", "tab-overview", "tab-speed", "tab-hitboxes", "tab-music", "tab-appearance"};
    this->addLabel("M", 22.f, HEIGHT - 31.f, 20.f, SpeedUI::Theme::ACCENT, "logo");
    auto y = HEIGHT - 95.f;
    for (int i = 0; i < 5; ++i) {
        auto action = i == 0 ? 1 : i + 1;
        this->addButton(labels[i + 1], 10.f, y - i * 58.f, 44.f, 42.f, ids[i + 1], SCREEN, static_cast<float>(action), m_screen == action - 1);
    }
    this->addButton(labels[5], 10.f, 14.f, 44.f, 42.f, ids[5], SCREEN, 5.f, m_screen == 4);
    this->addLabel("MITE CONTROL CENTER", 84.f, HEIGHT - 33.f, 17.f, SpeedUI::Theme::TEXT, "title");
    this->addLabel("MODULES", 84.f, HEIGHT - 78.f, 10.f, SpeedUI::Theme::MUTED, "modules-label");
    static constexpr char const* cats[] = {"Core gameplay", "Visuals & hitboxes", "Music & audio", "Appearance"};
    for (int i = 0; i < 4; ++i) {
        this->addButton(cats[i], 78.f, HEIGHT - 122.f - i * 48.f, 160.f, 38.f, (std::string("category-") + std::to_string(i)).c_str(), SCREEN, static_cast<float>(i == 0 ? 1 : i + 1), false);
    }
    this->addLabel("SAFE MODE", 84.f, 44.f, 10.f, SpeedUI::Theme::MUTED, "safe-mode-label");
    this->addLabel("Practice-focused", 84.f, 26.f, 12.f, SpeedUI::Theme::ACCENT, "safe-mode-value");
}

void SpeedPopup::buildOverview() {
    this->addLabel("Overview", 278.f, HEIGHT - 38.f, 18.f, SpeedUI::Theme::TEXT, "overview-title");
    this->addLabel("Choose a module to adjust its live controls", 278.f, HEIGHT - 62.f, 11.f, SpeedUI::Theme::MUTED, "overview-hint");
    static constexpr char const* names[] = {"Speed control", "Hitbox viewer", "Music override", "No death effect", "Instant respawn", "FPS counter"};
    static constexpr char const* ids[] = {"speed-enabled", "hitbox-player", "music-override", "no-death-effect", "instant-respawn", "show-fps"};
    for (int i = 0; i < 6; ++i) {
        auto col = i % 2;
        auto row = i / 2;
        auto x = 278.f + col * 232.f;
        auto y = HEIGHT - 158.f - row * 112.f;
        this->addButton(names[i], x, y, 214.f, 84.f, (std::string("overview-card-") + std::to_string(i)).c_str(), 80 + i, 0.f, settingBool(ids[i]));
        this->addLabel(settingBool(ids[i]) ? "ACTIVE" : "OFF", x + 12.f, y + 23.f, 10.f, settingBool(ids[i]) ? SpeedUI::Theme::ACCENT : SpeedUI::Theme::MUTED, (std::string("overview-status-") + std::to_string(i)).c_str());
    }
}

void SpeedPopup::buildSpeed() {
    this->addLabel("Speed control", 278.f, HEIGHT - 38.f, 18.f, SpeedUI::Theme::TEXT, "speed-title");
    this->addLabel("LIVE GAME SPEED", 278.f, HEIGHT - 105.f, 10.f, SpeedUI::Theme::MUTED, "speed-label");
    this->addLabel(fmt::format("{:.2f}x", SpeedControl::speed()), 278.f, HEIGHT - 150.f, 34.f, SpeedUI::Theme::ACCENT, "speed-value");
    this->addButton("−", 278.f, HEIGHT - 220.f, 58.f, 46.f, "speed-minus", SPEED_DOWN, 0.f);
    this->addButton("+", 345.f, HEIGHT - 220.f, 58.f, 46.f, "speed-plus", SPEED_UP, 0.f);
    this->addButton("Reset 1.0x", 418.f, HEIGHT - 220.f, 116.f, 46.f, "speed-reset", SPEED_RESET, 0.f);
    static constexpr float presets[] = {0.25f, 0.5f, 1.f, 1.5f, 2.f, 3.f};
    for (int i = 0; i < 6; ++i) {
        auto label = fmt::format("{:.2f}x", presets[i]);
        this->addButton(label, 278.f + (i % 3) * 84.f, HEIGHT - 288.f - (i / 3) * 54.f, 72.f, 42.f, (std::string("speed-preset-") + std::to_string(i)).c_str(), 60, presets[i]);
    }
    this->addButton(settingBool("speed-enabled") ? "Speedhack: ON" : "Speedhack: OFF", 278.f, 156.f, 238.f, 38.f, "speed-enabled-toggle", SPEED_TOGGLE, 0.f, settingBool("speed-enabled"));
    this->addButton(settingBool("speed-indicator") ? "Indicator: ON" : "Indicator: OFF", 278.f, 108.f, 238.f, 38.f, "speed-indicator-toggle", INDICATOR_TOGGLE, 0.f, settingBool("speed-indicator"));
    this->addButton(settingBool("speed-music") ? "Pitch sync: ON" : "Pitch sync: OFF", 278.f, 60.f, 238.f, 38.f, "speed-pitch-toggle", MUSIC_PITCH_TOGGLE, 0.f, settingBool("speed-music"));
    this->addLabel("Changing time scale does not speed up music.", 278.f, 32.f, 10.f, SpeedUI::Theme::MUTED, "music-sync-note");
}

void SpeedPopup::buildHitboxes() {
    this->addLabel("Hitbox viewer", 278.f, HEIGHT - 38.f, 18.f, SpeedUI::Theme::TEXT, "hitbox-title");
    this->addButton("Player hitbox", 278.f, HEIGHT - 130.f, 230.f, 42.f, "hitbox-player-toggle", HITBOX_PLAYER, 0.f, settingBool("hitbox-player"));
    this->addButton("Hazards", 278.f, HEIGHT - 182.f, 230.f, 42.f, "hitbox-hazard-toggle", HITBOX_HAZARD, 0.f, settingBool("hitbox-hazards"));
    this->addButton("Ground / solids", 278.f, HEIGHT - 234.f, 230.f, 42.f, "hitbox-ground-toggle", HITBOX_GROUND, 0.f, settingBool("hitbox-ground"));
    this->addButton("Hide on death", 278.f, HEIGHT - 286.f, 230.f, 42.f, "hitbox-death-toggle", HITBOX_DEATH, 0.f, settingBool("hitbox-hide-death"));
    this->addLabel("Color", 278.f, HEIGHT - 350.f, 12.f, SpeedUI::Theme::TEXT, "hitbox-color-label");
    for (int i = 0; i < 6; ++i) {
        auto c = hitboxColor(i);
        this->addBlock(278.f + i * 38.f, HEIGHT - 397.f, 28.f, 28.f, rgba(c), rgba(i == settingInt("hitbox-color") ? SpeedUI::Theme::TEXT : SpeedUI::Theme::BORDER), (std::string("hitbox-swatch-") + std::to_string(i)).c_str());
        m_regions.push_back({{278.f + i * 38.f, HEIGHT - 397.f, 28.f, 28.f}, HITBOX_COLOR, static_cast<float>(i)});
    }
    this->addButton(fmt::format("Opacity: {:.0f}%", Mod::get()->getSettingValue<double>("hitbox-opacity") * 100.0), 278.f, 110.f, 134.f, 36.f, "hitbox-opacity-down", HITBOX_OPACITY, -0.05f);
    this->addButton("Opacity +", 420.f, 110.f, 88.f, 36.f, "hitbox-opacity-up", HITBOX_OPACITY, 0.05f);
    this->addButton(fmt::format("Thickness: {:.1f}px", Mod::get()->getSettingValue<double>("hitbox-thickness")), 278.f, 64.f, 134.f, 36.f, "hitbox-thickness-down", HITBOX_THICKNESS, -0.5f);
    this->addButton("Thickness +", 420.f, 64.f, 88.f, 36.f, "hitbox-thickness-up", HITBOX_THICKNESS, 0.5f);
}

void SpeedPopup::buildMusic() {
    static constexpr char const* songs[] = {"Stereo Madness", "Back on Track", "Polargeist", "Dry Out", "Base After Base", "Can't Let Go", "Jumper", "Time Machine", "Cycles", "xStep"};
    this->addLabel("Music & audio", 278.f, HEIGHT - 38.f, 18.f, SpeedUI::Theme::TEXT, "music-title");
    this->addButton(settingBool("music-override") ? "Override: ON" : "Override: OFF", 278.f, HEIGHT - 112.f, 220.f, 42.f, "music-override-toggle", MUSIC_TOGGLE, 0.f, settingBool("music-override"));
    this->addButton(settingBool("music-loop") ? "Loop: ON" : "Loop: OFF", 278.f, HEIGHT - 164.f, 220.f, 42.f, "music-loop-toggle", MUSIC_LOOP, 0.f, settingBool("music-loop"));
    this->addLabel("OFFICIAL TRACKS", 278.f, HEIGHT - 218.f, 10.f, SpeedUI::Theme::MUTED, "music-track-label");
    auto selected = std::clamp(settingInt("music-song") - 1, 0, 9);
    for (int i = 0; i < 10; ++i) {
        auto y = HEIGHT - 262.f - i * 27.f;
        auto text = fmt::format("{}  {}", i + 1, songs[i]);
        this->addButton(text, 278.f, y, 230.f, 24.f, (std::string("music-track-") + std::to_string(i)).c_str(), MUSIC_TRACK, static_cast<float>(i + 1), i == selected);
    }
}

void SpeedPopup::buildAppearance() {
    this->addLabel("Appearance & preferences", 278.f, HEIGHT - 38.f, 18.f, SpeedUI::Theme::TEXT, "appearance-title");
    this->addButton(settingBool("reduced-motion") ? "Reduced motion: ON" : "Reduced motion: OFF", 278.f, HEIGHT - 132.f, 240.f, 42.f, "appearance-motion", MOTION, 0.f, settingBool("reduced-motion"));
    this->addButton(fmt::format("UI scale: {:.2f}x", Mod::get()->getSettingValue<double>("ui-scale")), 278.f, HEIGHT - 184.f, 240.f, 42.f, "appearance-scale", UI_SCALE);
    this->addButton(settingBool("show-on-startup") ? "Startup menu: ON" : "Startup menu: OFF", 278.f, HEIGHT - 236.f, 240.f, 42.f, "appearance-startup", STARTUP, 0.f, settingBool("show-on-startup"));
    this->addButton(settingBool("compact-mode") ? "Compact mode: ON" : "Compact mode: OFF", 278.f, HEIGHT - 288.f, 240.f, 42.f, "appearance-compact", COMPACT, 0.f, settingBool("compact-mode"));
    this->addLabel("Hotkeys are configurable in Geode settings.", 278.f, HEIGHT - 344.f, 11.f, SpeedUI::Theme::MUTED, "appearance-keybind-note");
}

void SpeedPopup::buildQuickPanel() {
    this->addLabel("QUICK CONTROLS", 794.f, HEIGHT - 36.f, 11.f, SpeedUI::Theme::MUTED, "quick-heading");
    this->addLabel("ACTIVE MODULES", 794.f, HEIGHT - 78.f, 10.f, SpeedUI::Theme::MUTED, "quick-count-label");
    auto count = static_cast<int>(settingBool("speed-enabled")) + static_cast<int>(settingBool("hitbox-player")) + static_cast<int>(settingBool("hitbox-hazards")) + static_cast<int>(settingBool("music-override"));
    this->addLabel(std::to_string(count), 794.f, HEIGHT - 108.f, 22.f, SpeedUI::Theme::ACCENT, "quick-count");
    this->addLabel("CURRENT SPEED", 894.f, HEIGHT - 78.f, 10.f, SpeedUI::Theme::MUTED, "quick-speed-label");
    this->addLabel(fmt::format("{:.2f}x", SpeedControl::speed()), 894.f, HEIGHT - 108.f, 22.f, SpeedUI::Theme::ACCENT, "quick-speed");
    this->addButton("−  speed", 794.f, HEIGHT - 170.f, 196.f, 36.f, "quick-speed-down", SPEED_DOWN);
    this->addButton("+  speed", 794.f, HEIGHT - 216.f, 196.f, 36.f, "quick-speed-up", SPEED_UP);
    this->addButton(settingBool("speed-enabled") ? "Speed: ON" : "Speed: OFF", 794.f, HEIGHT - 262.f, 196.f, 36.f, "quick-speed-toggle", SPEED_TOGGLE, 0.f, settingBool("speed-enabled"));
    this->addButton(settingBool("hitbox-player") ? "Hitboxes: ON" : "Hitboxes: OFF", 794.f, HEIGHT - 308.f, 196.f, 36.f, "quick-hitbox-toggle", HITBOX_PLAYER, 0.f, settingBool("hitbox-player"));
    this->addButton(settingBool("music-override") ? "Music: ON" : "Music: OFF", 794.f, HEIGHT - 354.f, 196.f, 36.f, "quick-music-toggle", MUSIC_TOGGLE, 0.f, settingBool("music-override"));
    this->addButton("Close  ×", 794.f, 20.f, 196.f, 38.f, "close", CLOSE);
    this->addLabel("Safe play: practice recommended", 794.f, 74.f, 9.f, SpeedUI::Theme::MUTED, "safe-footer");
    this->addLabel("Geode SDK 6.1.0  •  GD 2.2091", 794.f, 48.f, 9.f, SpeedUI::Theme::MUTED, "version-footer");
}

void SpeedPopup::activate(int action, float value) {
    if (action == CLOSE) { this->removeFromParentAndCleanup(true); return; }
    if (action == SCREEN) { m_screen = std::clamp(static_cast<int>(value) - 1, 0, 4); this->build(); return; }
    if (action == SPEED_DOWN) SpeedControl::adjust(-0.1f);
    else if (action == SPEED_UP) SpeedControl::adjust(0.1f);
    else if (action == SPEED_RESET) SpeedControl::reset();
    else if (action == SPEED_TOGGLE) SpeedControl::setEnabled(!SpeedControl::enabled());
    else if (action == INDICATOR_TOGGLE) setBool("speed-indicator", !settingBool("speed-indicator"));
    else if (action == MUSIC_PITCH_TOGGLE) setBool("speed-music", !settingBool("speed-music"));
    else if (action == HITBOX_PLAYER) setBool("hitbox-player", !settingBool("hitbox-player"));
    else if (action == HITBOX_HAZARD) setBool("hitbox-hazards", !settingBool("hitbox-hazards"));
    else if (action == HITBOX_GROUND) setBool("hitbox-ground", !settingBool("hitbox-ground"));
    else if (action == HITBOX_DEATH) setBool("hitbox-hide-death", !settingBool("hitbox-hide-death"));
    else if (action == HITBOX_COLOR) setInt("hitbox-color", static_cast<int>(value));
    else if (action == HITBOX_OPACITY) {
        auto next = std::clamp(Mod::get()->getSettingValue<double>("hitbox-opacity") + value, 0.1, 1.0);
        Mod::get()->setSettingValue<double>("hitbox-opacity", next);
    }
    else if (action == HITBOX_THICKNESS) {
        auto next = std::clamp(Mod::get()->getSettingValue<double>("hitbox-thickness") + value, 1.0, 5.0);
        Mod::get()->setSettingValue<double>("hitbox-thickness", next);
    }
    else if (action == MUSIC_TOGGLE) setBool("music-override", !settingBool("music-override"));
    else if (action == MUSIC_LOOP) setBool("music-loop", !settingBool("music-loop"));
    else if (action == MUSIC_TRACK) setInt("music-song", static_cast<int>(value));
    else if (action == MOTION) setBool("reduced-motion", !settingBool("reduced-motion"));
    else if (action == UI_SCALE) {
        auto size = Mod::get()->getSettingValue<double>("ui-scale");
        Mod::get()->setSettingValue<double>("ui-scale", size < 0.9 ? 1.0 : size < 1.1 ? 1.25 : 0.75);
    }
    else if (action == STARTUP) setBool("show-on-startup", !settingBool("show-on-startup"));
    else if (action == COMPACT) setBool("compact-mode", !settingBool("compact-mode"));
    else if (action >= 80 && action <= 85) {
        static constexpr char const* keys[] = {"speed-enabled", "hitbox-player", "music-override", "no-death-effect", "instant-respawn", "show-fps"};
        setBool(keys[action - 80], !settingBool(keys[action - 80]));
    }
    else if (action == 60) SpeedControl::setSpeed(value);
    this->build();
}
