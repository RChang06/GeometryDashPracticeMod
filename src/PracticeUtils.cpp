// PracticeUtils.cpp
#include "PracticeUtils.hpp"
#include <Geode/cocos/CCDirector.h>       // CCDirector
#include <Geode/binding/PlayLayer.hpp>  
#include <Geode/cocos/CCDirector.h>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/ui/BasedButtonSprite.hpp> // for creating circular buttons

  // PlayLayer
using namespace geode::prelude;
using namespace std;
bool isInPracticeMode() {
    if (auto scene = CCDirector::get()->getRunningScene()) {
        if (auto playLayer = scene->getChildByType<PlayLayer>(0)) {
            return playLayer->m_isPracticeMode;
        }
    }
    return false;
}
// Move existing buttons
//sprite comes from CCNode own set of functions for getpos etc

void centerButtonMove(PauseLayer* self, std::string spriteName, float shiftX, float shiftY) {
    if (auto buttonMenu = self->getChildByID("center-button-menu")) {
        if (auto btn = buttonMenu->getChildByID(spriteName)) {
            auto winSize = CCDirector::get()->getWinSize();
            float x, y;
            btn->getPosition(&x, &y);

            btn->setPosition(x - winSize.width * shiftX, y - winSize.height * shiftY);
            log::info("Moved '{}' button", spriteName);
        } else {
            log::warn("Button '{}' not found in center menu.", spriteName);
        }
    }
}

void addNewButtonRightOfRetry(PauseLayer* self, SEL_MenuHandler handler) {
    if (auto buttonMenu = self->getChildByID("center-button-menu")) {
        if (auto retryBtn = buttonMenu->getChildByID("retry-button")) {
            float x, y;
            retryBtn->getPosition(&x, &y);

            // Create a visible button with text (uses built-in GD assets)
            auto sprite = ButtonSprite::create("Options");
            sprite->setScale(0.9f); // match size of other buttons
            auto winSize = CCDirector::get()->getWinSize();
            // Create clickable menu item (like your MyLayer example)
            auto newBtn = CCMenuItemSpriteExtra::create(
                sprite,
                self,
                handler// no click logic yet — just visible
            );
            //set id
            buttonMenu->addChild(newBtn);
            newBtn->setID("extra-practice-button");
            newBtn->setPosition(x + winSize.width*0.2f, y);
            log::info("Added new button to the left of retry-button.");
        }
    }
}
