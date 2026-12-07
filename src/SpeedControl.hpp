#pragma once

#include <Geode/Geode.hpp>

class SpeedControl {
public:
    static float speed();
    static bool enabled();
    static bool inLevel();
    static void setEnabled(bool value);
    static void setInLevel(bool value);
    static void adjust(float delta);
    static void setSpeed(float value);
    static void reset();
    static void apply();
};
