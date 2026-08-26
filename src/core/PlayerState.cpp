#include <Geode/Geode.hpp>
#include <Geode/binding/PlayerObject.hpp>
#include "PlayerState.hpp"

using namespace geode::prelude;


// I tried bro, this shit is tragic to use lol
const char* modeName(ModeOverride v) {
    switch (v) {
        case ModeOverride::Cube:   return "Cube";
        case ModeOverride::Ship:   return "Ship";
        case ModeOverride::Ball:   return "Ball";
        case ModeOverride::Ufo:    return "UFO";
        case ModeOverride::Wave:   return "Wave";
        case ModeOverride::Robot:  return "Robot";
        case ModeOverride::Spider: return "Spider";
        case ModeOverride::Swing:  return "Swing";
        default:                   return "Default";
    }
}

const char* speedName(SpeedOverride v) {
    switch (v) {
        case SpeedOverride::Half:   return "0.5x";
        case SpeedOverride::Normal: return "1x";
        case SpeedOverride::Double: return "2x";
        case SpeedOverride::Triple: return "3x";
        case SpeedOverride::Quad:   return "4x";
        default:                    return "Default";
    }
}

const char* sizeName(SizeOverride v) {
    switch (v) {
        case SizeOverride::Normal: return "Normal";
        case SizeOverride::Mini:   return "Mini";
        default:                   return "Default";
    }
}

void applyMode(PlayerObject* p, ModeOverride mode) {
    if (mode == ModeOverride::Default) return;

    // cube is just every other mode switched off
    p->toggleFlyMode(false, false);
    p->toggleBirdMode(false, false);
    p->toggleRollMode(false, false);
    p->toggleDartMode(false, false);
    p->toggleRobotMode(false, false);
    p->toggleSpiderMode(false, false);
    p->toggleSwingMode(false, false);

    switch (mode) {
        case ModeOverride::Ship:   p->toggleFlyMode(true, false); break;
        case ModeOverride::Ufo:    p->toggleBirdMode(true, false); break;
        case ModeOverride::Ball:   p->toggleRollMode(true, false); break;
        case ModeOverride::Wave:   p->toggleDartMode(true, false); break;
        case ModeOverride::Robot:  p->toggleRobotMode(true, false); break;
        case ModeOverride::Spider: p->toggleSpiderMode(true, false); break;
        case ModeOverride::Swing:  p->toggleSwingMode(true, false); break;
        default: break;
    }
}

void applySpeed(PlayerObject* p, SpeedOverride speed) {
    if (speed == SpeedOverride::Default) return;
    switch (speed) {
        case SpeedOverride::Half:   p->m_playerSpeed = 0.7f; break;
        case SpeedOverride::Normal: p->m_playerSpeed = 0.9f; break;
        case SpeedOverride::Double: p->m_playerSpeed = 1.1f; break;
        case SpeedOverride::Triple: p->m_playerSpeed = 1.3f; break;
        case SpeedOverride::Quad:   p->m_playerSpeed = 1.6f; break;
        default: break;
    }
}

void applySize(PlayerObject* p, SizeOverride size) {
    if (size == SizeOverride::Default) return;
    p->togglePlayerScale(size == SizeOverride::Mini, false);
    p->updatePlayerScale();
}
