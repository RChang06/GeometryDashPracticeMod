#pragma once
#include <Geode/Geode.hpp>
#include "../core/Teleport.hpp"

using namespace geode::prelude;

class SimplePlayer;
class ModeGrid;

class PracticeOptionsLayer : public CCLayerColor {
protected:
    bool init();
    // block touches from reaching whatever is underneath
    virtual void registerWithTouchDispatcher();
    virtual bool ccTouchBegan(CCTouch* touch, CCEvent* event);

    TeleportOptions m_opts;
    CCLabelBMFont* m_percentLabel = nullptr;
    CCLabelBMFont* m_yLabel = nullptr;
    CCLabelBMFont* m_modeLabel = nullptr;
    CCLabelBMFont* m_speedLabel = nullptr;
    CCLabelBMFont* m_sizeLabel = nullptr;
    SimplePlayer* m_modePreview = nullptr;
    ModeGrid* m_modeGrid = nullptr;

    void addSelector(CCMenu* menu, const char* title, CCLabelBMFont*& out,
                     SEL_MenuHandler prev, SEL_MenuHandler next, float y);
    void buildModeRow(CCMenu* menu, float y);
    void refreshLabels();

public:
    static PracticeOptionsLayer* create();
    void onClose(CCObject*);
    void onToggleFeature(CCObject*);

    void onPercentSlider(CCObject*);
    void onYSlider(CCObject*);
    void onSpeedPrev(CCObject*);
    void onSpeedNext(CCObject*);
    void onSizePrev(CCObject*);
    void onSizeNext(CCObject*);
    void onOpenModeGrid(CCObject*);
    void onTeleport(CCObject*);
};
