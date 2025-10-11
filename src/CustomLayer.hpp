#pragma once
using namespace geode::prelude;

class MyCustomLayer : public CCLayerColor {
protected:
    bool init();
     // Override touch functions to block touches below
    virtual void registerWithTouchDispatcher(); // 👈 declare override

    virtual bool ccTouchBegan(CCTouch* touch, CCEvent* event); // declaration only


public:
    static MyCustomLayer* create();
    void onClose(CCObject*);
};