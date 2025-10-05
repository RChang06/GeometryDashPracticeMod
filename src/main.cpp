#include <Geode/modify/PauseLayer.hpp>
#include <Geode/binding/PlayLayer.hpp>
#include <Geode/ui/BasedButtonSprite.hpp> // for creating circular buttons
#include <Geode/cocos/cocoa/CCGeometry.h>
#include <Geode/cocos/CCDirector.h>
#include <Geode/cocos/layers_scenes_transitions_nodes/CCLayer.h>
#include<string>
#include<iostream>

using namespace geode::prelude;
using namespace std;
//addnewbutton identifier to allow modify to work

class MyCustomLayer : public CCLayerColor {
protected:
    bool init() {
        if (!CCLayerColor::initWithColor({0, 0, 0, 125})) // semi-transparent black
            return false;

        auto winSize = CCDirector::get()->getWinSize();

        auto label = CCLabelBMFont::create("Options", "smallFont.fnt");
        label->setPosition(winSize.width / 2, winSize.height - 50);
        this->addChild(label);

        auto backBtnSprite = ButtonSprite::create("Close", "goldFont.fnt", "GJ_button_01.png", 0.7f);
        auto backBtn = CCMenuItemSpriteExtra::create(
            backBtnSprite,
            this,
            menu_selector(MyCustomLayer::onClose)
        );

        auto menu = CCMenu::create();
        menu->addChild(backBtn);
        menu->setPosition(winSize.width / 2, 80);
        this->addChild(menu);

        this->setKeypadEnabled(true);
        return true;
    }

public:
    static MyCustomLayer* create() {
        auto ret = new MyCustomLayer();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    void onClose(CCObject*) {
        this->removeFromParentAndCleanup(true);
    }
};

void addNewButtonRightOfRetry(PauseLayer* self);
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

// Add new button to the LEFT of retry-button
//crashed for now fix later


class $modify(ExtraButtonMod, PauseLayer) {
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
            addNewButtonRightOfRetry(this);
        } else {
            log::info("Not in practice mode — no UI changes.");
        }
    }
};
void addNewButtonRightOfRetry(PauseLayer* self) {
    if (auto buttonMenu = self->getChildByID("center-button-menu")) {
        if (auto retryBtn = buttonMenu->getChildByID("retry-button")) {
            float x, y;
            retryBtn->getPosition(&x, &y);

            // Create a visible button with text (uses built-in GD assets)
            auto sprite = ButtonSprite::create("Extra Options");
            sprite->setScale(0.9f); // match size of other buttons
            auto winSize = CCDirector::get()->getWinSize();
            // Create clickable menu item (like your MyLayer example)
            auto newBtn = CCMenuItemSpriteExtra::create(
                sprite,
                self,
                menu_selector(ExtraButtonMod::onMyButton)// no click logic yet — just visible
            );
            //set id
            buttonMenu->addChild(newBtn);
            newBtn->setID("extra-practice-button");
            newBtn->setPosition(x + winSize.width*0.2f, y);
            log::info("Added new button to the left of retry-button.");
        }
    }
}