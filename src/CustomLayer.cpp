
#include "CustomLayer.hpp"
#include <Geode/ui/BasedButtonSprite.hpp> // for creating circular buttons
#include <Geode/cocos/CCDirector.h>
#include <Geode/cocos/layers_scenes_transitions_nodes/CCLayer.h>
#include <Geode/Geode.hpp>
#include<iostream>
using namespace cocos2d;
using namespace geode::prelude;



bool MyCustomLayer::init() {
    if (!CCLayerColor::initWithColor({0, 0, 0, 125})) // semi-transparent black
        return false;
    //std::cout<<priority;
    this->setKeypadEnabled(true);
    this->setTouchEnabled(true);

 // high enough to block layers below

    auto winSize = CCDirector::get()->getWinSize();

    auto label = CCLabelBMFont::create("Options", "bigFont.fnt");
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


MyCustomLayer* MyCustomLayer::create() {
    auto ret = new MyCustomLayer();
    if (ret && ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

void MyCustomLayer::onClose(CCObject*) {
    this->removeFromParentAndCleanup(true);
}
void MyCustomLayer::registerWithTouchDispatcher()
{
    CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -128, true);
}
bool MyCustomLayer::ccTouchBegan(CCTouch* touch, CCEvent* event) {
    return true; // claim it
}