#include "SpeedControl.hpp"
#include <algorithm>
#include <cmath>
#include <Geode/loader/Mod.hpp>
#include <Geode/cocos/CCDirector.h>

using namespace geode::prelude;

namespace {
    constexpr float MIN_SPEED = 0.10f;
    constexpr float MAX_SPEED = 5.00f;
    constexpr float DEFAULT_SPEED = 1.00f;
    bool s_inLevel = false;
}

float SpeedControl::speed() {
    auto value = static_cast<float>(Mod::get()->getSettingValue<double>("speed-value"));
    return std::clamp(value, MIN_SPEED, MAX_SPEED);
}

bool SpeedControl::enabled() {
    return Mod::get()->getSettingValue<bool>("speed-enabled");
}

bool SpeedControl::inLevel() { return s_inLevel; }

void SpeedControl::setEnabled(bool value) {
    Mod::get()->setSettingValue<bool>("speed-enabled", value);
    apply();
}

void SpeedControl::setInLevel(bool value) {
    s_inLevel = value;
    apply();
}

void SpeedControl::adjust(float delta) { setSpeed(speed() + delta); }

void SpeedControl::setSpeed(float value) {
    auto snapped = std::round(value / 0.10f) * 0.10f;
    Mod::get()->setSettingValue<double>("speed-value", std::clamp(static_cast<double>(snapped), 0.10, 5.00));
    apply();
}

void SpeedControl::reset() { setSpeed(DEFAULT_SPEED); }

void SpeedControl::apply() {
    auto scale = s_inLevel && enabled() ? speed() : DEFAULT_SPEED;
    auto director = CCDirector::sharedDirector();
    auto scheduler = director ? director->getScheduler() : nullptr;
    if (scheduler) scheduler->setTimeScale(scale);
}
