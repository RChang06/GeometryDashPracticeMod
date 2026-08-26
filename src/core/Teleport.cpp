#include <Geode/Geode.hpp>
#include <Geode/binding/PlayLayer.hpp>
#include <Geode/binding/PlayerObject.hpp>
#include <Geode/cocos/CCDirector.h>
#include "Teleport.hpp"

using namespace geode::prelude;

bool teleportPlayer(const TeleportOptions& opts) {
    auto scene = CCDirector::get()->getRunningScene();
    if (!scene) return false;

    auto pl = scene->getChildByType<PlayLayer>(0);
    if (!pl || !pl->m_player1) {
        log::warn("no playlayer to teleport in");
        return false;
    }

    float targetX = pl->m_levelLength * opts.percent / 100.f;

    for (auto p : {pl->m_player1, pl->m_player2}) {
        if (!p) continue;
        p->setPosition({targetX, opts.y});
        applyMode(p, opts.mode);
        applySpeed(p, opts.speed);
        applySize(p, opts.size);
    }

    // same thing checkpoint loading does, otherwise the camera slides over from wherever you were
    pl->resetCamera();
    pl->updateProgressbar();

    log::info("teleported to {}%", opts.percent);
    return true;
}
