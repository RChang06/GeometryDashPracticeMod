#include <Geode/Geode.hpp>
#include <Geode/ui/BasedButtonSprite.hpp>
#include <Geode/binding/SimplePlayer.hpp>
#include <Geode/cocos/extensions/GUI/CCControlExtension/CCScale9Sprite.h>
#include "ModeGrid.hpp"

using namespace cocos2d;
using namespace geode::prelude;

IconType iconForMode(ModeOverride m) {
    switch (m) {
        case ModeOverride::Ship:   return IconType::Ship;
        case ModeOverride::Ball:   return IconType::Ball;
        case ModeOverride::Ufo:    return IconType::Ufo;
        case ModeOverride::Wave:   return IconType::Wave;
        case ModeOverride::Robot:  return IconType::Robot;
        case ModeOverride::Spider: return IconType::Spider;
        case ModeOverride::Swing:  return IconType::Swing;
        default:                   return IconType::Cube;
    }
}

bool ModeGrid::init(std::function<void(ModeOverride)> callback) {
    if (!CCNode::init()) return false;
    m_callback = std::move(callback);

    auto bg = extension::CCScale9Sprite::create("GJ_square01.png");
    bg->setContentSize({260.f, 210.f});
    this->addChild(bg);

    auto heading = CCLabelBMFont::create("Pick Mode", "bigFont.fnt");
    heading->setScale(0.5f);
    heading->setPosition(0.f, 80.f);
    this->addChild(heading);

    auto menu = CCMenu::create();
    menu->setPosition(0.f, 0.f);
    this->addChild(menu);

    for (int i = 0; i < kModeCount; i++) {
        auto mode = static_cast<ModeOverride>(i);

        CCNode* face = nullptr;
        if (mode == ModeOverride::Default) {
            face = ButtonSprite::create("Def", "goldFont.fnt", "GJ_button_04.png", 0.6f);
        } else {
            auto icon = SimplePlayer::create(1);
            icon->updatePlayerFrame(1, iconForMode(mode));
            icon->setScale(0.75f);
            face = icon;
        }

        auto item = CCMenuItemSpriteExtra::create(face, this, menu_selector(ModeGrid::onPick));
        item->setPosition((i % 3 - 1) * 75.f, 35.f - (i / 3) * 55.f);
        item->setTag(i);
        menu->addChild(item);
    }

    return true;
}

ModeGrid* ModeGrid::create(std::function<void(ModeOverride)> callback) {
    auto ret = new ModeGrid();
    if (ret && ret->init(std::move(callback))) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

void ModeGrid::onPick(CCObject* sender) {
    auto item = static_cast<CCNode*>(sender);
    if (m_callback) m_callback(static_cast<ModeOverride>(item->getTag()));
}
