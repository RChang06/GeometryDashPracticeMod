#pragma once
#include <Geode/Geode.hpp>
#include <functional>
#include "../core/PlayerState.hpp"

using namespace geode::prelude;

// Default has no icon of its own so it borrows the cube one
IconType iconForMode(ModeOverride m);

// grid of gamemode icons, hidden until the mode row gets tapped
class ModeGrid : public CCNode {
protected:
    std::function<void(ModeOverride)> m_callback;
    bool init(std::function<void(ModeOverride)> callback);

public:
    static ModeGrid* create(std::function<void(ModeOverride)> callback);
    void onPick(CCObject* sender);
};
