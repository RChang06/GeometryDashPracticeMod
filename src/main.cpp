#include <Geode/modify/PauseLayer.hpp>
#include <Geode/binding/PlayLayer.hpp>
#include <Geode/ui/BasedButtonSprite.hpp> // for creating circular buttons
#include <Geode/cocos/CCDirector.h>
#include <Geode/cocos/layers_scenes_transitions_nodes/CCLayer.h>
#include <string>
#include <iostream>
#include "PracticeUtils.hpp"
#include "CustomLayer.hpp"


using namespace geode::prelude;
using namespace std;
//addnewbutton identifier to allow modify to work




class $modify( ExtraButtonMod, PauseLayer) {
    void onMyButton(CCObject* target) {
        auto layer = MyCustomLayer::create();
        CCDirector::get()->getRunningScene()->addChild(layer, 100); 
    }
    void customSetup() override {
        PauseLayer::customSetup();
        if (isInPracticeMode()) {
            float shiftX = 0.1f;
            float shiftY = 0;
            log::info("Practice mode detected — adjusting UI...");
            // Move existing buttons
            centerButtonMove(this, "practice-button", shiftX, shiftY);
            centerButtonMove(this, "play-button", shiftX, shiftY);
            centerButtonMove(this, "exit-button", shiftX, shiftY);
            centerButtonMove(this, "retry-button", shiftX, shiftY);

            // Add new button to the left of retry-button
            //will crash
            addNewButtonRightOfRetry(this, menu_selector(ExtraButtonMod::onMyButton) );
        } else {
            log::info("Not in practice mode — no UI changes.");
        }
    }
};
