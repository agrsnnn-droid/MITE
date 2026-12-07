#include <Geode/Geode.hpp>
#include <Geode/binding/PlayLayer.hpp>
#include "SpeedControl.hpp"
#include "SpeedPopup.hpp"

using namespace geode::prelude;

void registerSpeedHotkeys(PlayLayer* layer) {
    if (!layer) return;
    layer->addEventListener(KeybindSettingPressedEventV3(Mod::get(), "open-menu-key"), [](Keybind const&, bool down, bool repeat, double) {
        if (!down || repeat) return;
        auto director = CCDirector::sharedDirector();
        auto scene = director ? director->getRunningScene() : nullptr;
        if (!scene) return;
        if (auto panel = scene->getChildByID("batorisanciyt.mite/dashboard")) {
            panel->removeFromParentAndCleanup(true);
            return;
        }
        auto popup = SpeedPopup::create();
        if (!popup) return;
        popup->setID("batorisanciyt.mite/dashboard");
        popup->show();
    });
    layer->addEventListener(KeybindSettingPressedEventV3(Mod::get(), "speed-up"), [](Keybind const&, bool down, bool repeat, double) {
        if (down && !repeat && SpeedControl::inLevel()) SpeedControl::adjust(0.1f);
    });
    layer->addEventListener(KeybindSettingPressedEventV3(Mod::get(), "speed-down"), [](Keybind const&, bool down, bool repeat, double) {
        if (down && !repeat && SpeedControl::inLevel()) SpeedControl::adjust(-0.1f);
    });
    layer->addEventListener(KeybindSettingPressedEventV3(Mod::get(), "speed-reset"), [](Keybind const&, bool down, bool repeat, double) {
        if (down && !repeat && SpeedControl::inLevel()) SpeedControl::reset();
    });
}
