#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/cocos/CCDirector.h>
#include "../util/PracticeUtils.hpp"
#include "../ui/PracticeOptionsLayer.hpp"

using namespace geode::prelude;

class $modify( ExtraButtonMod, PauseLayer) {
    void onMyButton(CCObject* target) {
        auto layer = PracticeOptionsLayer::create();
        CCDirector::get()->getRunningScene()->addChild(layer, 100);
    }
    void customSetup() override {
        PauseLayer::customSetup();
        if (isInPracticeMode()) {
            float shiftX = 0.1f;
            float shiftY = 0;
            log::info("practice mode, adjusting ui");
            // Move existing buttons
            centerButtonMove(this, "practice-button", shiftX, shiftY);
            centerButtonMove(this, "play-button", shiftX, shiftY);
            centerButtonMove(this, "exit-button", shiftX, shiftY);
            centerButtonMove(this, "retry-button", shiftX, shiftY);

            // Add new button to the left of retry-button
            //will crash
            addNewButtonRightOfRetry(this, menu_selector(ExtraButtonMod::onMyButton) );
        } else {
            log::info("not practice mode, ui untouched");
        }
    }
};
