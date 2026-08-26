#pragma once
#include "PlayerState.hpp"

struct TeleportOptions {
    float percent = 0.f;
    float y = 105.f;
    ModeOverride mode = ModeOverride::Default;
    SpeedOverride speed = SpeedOverride::Default;
    SizeOverride size = SizeOverride::Default;
};

bool teleportPlayer(const TeleportOptions& opts);
