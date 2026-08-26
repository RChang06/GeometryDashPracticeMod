#include <Geode/Geode.hpp>
#include <Geode/ui/BasedButtonSprite.hpp>
#include <Geode/cocos/CCDirector.h>
#include <Geode/binding/CCMenuItemToggler.hpp>
#include <Geode/binding/Slider.hpp>
#include <Geode/binding/SliderThumb.hpp>
#include <Geode/binding/SimplePlayer.hpp>
#include <Geode/cocos/extensions/GUI/CCControlExtension/CCScale9Sprite.h>
#include "PracticeOptionsLayer.hpp"
#include "ModeGrid.hpp"

using namespace cocos2d;
using namespace geode::prelude;

static constexpr float kMaxY = 600.f;
static constexpr float kPanelW = 400.f;
static constexpr float kPanelH = 290.f;

void PracticeOptionsLayer::addSelector(CCMenu* menu, const char* title, CCLabelBMFont*& out,
                               SEL_MenuHandler prev, SEL_MenuHandler next, float y) {
    auto c = CCDirector::get()->getWinSize() / 2.f;

    auto titleLabel = CCLabelBMFont::create(title, "bigFont.fnt");
    titleLabel->setScale(0.4f);
    titleLabel->setAnchorPoint({1.f, 0.5f});
    titleLabel->setPosition(c.width - 70.f, y);
    this->addChild(titleLabel);

    auto leftSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
    leftSpr->setScale(0.5f);
    auto leftBtn = CCMenuItemSpriteExtra::create(leftSpr, this, prev);
    leftBtn->setPosition(c.width - 40.f, y);
    menu->addChild(leftBtn);

    auto rightSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
    rightSpr->setScale(0.5f);
    rightSpr->setFlipX(true);
    auto rightBtn = CCMenuItemSpriteExtra::create(rightSpr, this, next);
    rightBtn->setPosition(c.width + 110.f, y);
    menu->addChild(rightBtn);

    out = CCLabelBMFont::create("Default", "goldFont.fnt");
    out->setScale(0.5f);
    out->setPosition(c.width + 35.f, y);
    this->addChild(out);
}

// mode gets an icon you tap instead of arrows, 9 values is too many to cycle
void PracticeOptionsLayer::buildModeRow(CCMenu* menu, float y) {
    auto c = CCDirector::get()->getWinSize() / 2.f;

    auto titleLabel = CCLabelBMFont::create("Mode", "bigFont.fnt");
    titleLabel->setScale(0.4f);
    titleLabel->setAnchorPoint({1.f, 0.5f});
    titleLabel->setPosition(c.width - 70.f, y);
    this->addChild(titleLabel);

    m_modePreview = SimplePlayer::create(1);
    m_modePreview->setScale(0.6f);
    auto iconBtn = CCMenuItemSpriteExtra::create(
        m_modePreview, this, menu_selector(PracticeOptionsLayer::onOpenModeGrid));
    iconBtn->setPosition(c.width - 40.f, y);
    menu->addChild(iconBtn);

    m_modeLabel = CCLabelBMFont::create("Default", "goldFont.fnt");
    m_modeLabel->setScale(0.5f);
    m_modeLabel->setPosition(c.width + 45.f, y);
    this->addChild(m_modeLabel);
}

void PracticeOptionsLayer::refreshLabels() {
    if (m_percentLabel) m_percentLabel->setString(fmt::format("Percent: {:.1f}%", m_opts.percent).c_str());
    if (m_yLabel)       m_yLabel->setString(fmt::format("Height: {:.0f}", m_opts.y).c_str());
    if (m_modeLabel)    m_modeLabel->setString(modeName(m_opts.mode));
    if (m_speedLabel)   m_speedLabel->setString(speedName(m_opts.speed));
    if (m_sizeLabel)    m_sizeLabel->setString(sizeName(m_opts.size));
    if (m_modePreview)  m_modePreview->updatePlayerFrame(1, iconForMode(m_opts.mode));
}

bool PracticeOptionsLayer::init() {
    if (!CCLayerColor::initWithColor({0, 0, 0, 125})) // semi-transparent black
        return false;

    this->setKeypadEnabled(true);
    this->setTouchEnabled(true);

    auto win = CCDirector::get()->getWinSize();
    auto c = win / 2.f;
    float top = c.height + kPanelH / 2.f;
    float bot = c.height - kPanelH / 2.f;

    auto panel = extension::CCScale9Sprite::create("GJ_square01.png");
    panel->setContentSize({kPanelW, kPanelH});
    panel->setPosition(c.width, c.height);
    this->addChild(panel);

    auto label = CCLabelBMFont::create("Options", "bigFont.fnt");
    label->setScale(0.7f);
    label->setPosition(c.width, top - 20.f);
    this->addChild(label);

    auto menu = CCMenu::create();
    menu->setPosition(0.f, 0.f);
    this->addChild(menu);

    // percent and height sliders drive where teleport drops you
    m_percentLabel = CCLabelBMFont::create("Percent: 0.0%", "goldFont.fnt");
    m_percentLabel->setScale(0.5f);
    m_percentLabel->setPosition(c.width, top - 46.f);
    this->addChild(m_percentLabel);

    auto percentSlider = Slider::create(this, menu_selector(PracticeOptionsLayer::onPercentSlider), 0.75f);
    percentSlider->setPosition(c.width, top - 66.f);
    percentSlider->setValue(0.f);
    this->addChild(percentSlider);

    m_yLabel = CCLabelBMFont::create("Height: 105", "goldFont.fnt");
    m_yLabel->setScale(0.5f);
    m_yLabel->setPosition(c.width, top - 90.f);
    this->addChild(m_yLabel);

    auto ySlider = Slider::create(this, menu_selector(PracticeOptionsLayer::onYSlider), 0.75f);
    ySlider->setPosition(c.width, top - 110.f);
    ySlider->setValue(m_opts.y / kMaxY);
    this->addChild(ySlider);

    buildModeRow(menu, top - 140.f);
    addSelector(menu, "Speed", m_speedLabel,
                menu_selector(PracticeOptionsLayer::onSpeedPrev),
                menu_selector(PracticeOptionsLayer::onSpeedNext), top - 168.f);
    addSelector(menu, "Size", m_sizeLabel,
                menu_selector(PracticeOptionsLayer::onSizePrev),
                menu_selector(PracticeOptionsLayer::onSizeNext), top - 196.f);

    auto toggleLabel = CCLabelBMFont::create("Practice attempts", "bigFont.fnt");
    toggleLabel->setScale(0.4f);
    toggleLabel->setAnchorPoint({1.f, 0.5f});
    toggleLabel->setPosition(c.width - 70.f, top - 224.f);
    this->addChild(toggleLabel);

    auto offSprite = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
    auto onSprite  = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
    auto togglePrtcAtt = CCMenuItemToggler::create(
        offSprite,
        onSprite,
        this,
        menu_selector(PracticeOptionsLayer::onToggleFeature)
    );
    togglePrtcAtt->setScale(0.6f);
    togglePrtcAtt->setPosition(c.width - 40.f, top - 224.f);
    menu->addChild(togglePrtcAtt);

    auto tpBtnSprite = ButtonSprite::create("Teleport", "goldFont.fnt", "GJ_button_01.png", 0.7f);
    auto tpBtn = CCMenuItemSpriteExtra::create(
        tpBtnSprite,
        this,
        menu_selector(PracticeOptionsLayer::onTeleport)
    );
    tpBtn->setPosition(c.width - 60.f, bot + 26.f);
    menu->addChild(tpBtn);

    auto backBtnSprite = ButtonSprite::create("Close", "goldFont.fnt", "GJ_button_01.png", 0.7f);
    auto backBtn = CCMenuItemSpriteExtra::create(
        backBtnSprite,
        this,
        menu_selector(PracticeOptionsLayer::onClose)
    );
    backBtn->setPosition(c.width + 60.f, bot + 26.f);
    menu->addChild(backBtn);

    m_modeGrid = ModeGrid::create([this](ModeOverride picked) {
        m_opts.mode = picked;
        m_modeGrid->setVisible(false);
        this->refreshLabels();
    });
    m_modeGrid->setPosition(c.width, c.height);
    m_modeGrid->setVisible(false);
    this->addChild(m_modeGrid, 10);

    refreshLabels();

    return true;
}

PracticeOptionsLayer* PracticeOptionsLayer::create() {
    auto ret = new PracticeOptionsLayer();
    if (ret && ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

void PracticeOptionsLayer::onClose(CCObject*) {
    this->removeFromParentAndCleanup(true);
}

void PracticeOptionsLayer::onToggleFeature(CCObject* sender) {
    auto toggler = typeinfo_cast<CCMenuItemToggler*>(sender);
    if (!toggler) return;

    bool isEnabled = toggler->isEnabled();
    // Save the state so it persists
    Mod::get()->setSavedValue("my-feature-enabled", isEnabled);
}

void PracticeOptionsLayer::onPercentSlider(CCObject* sender) {
    auto thumb = static_cast<SliderThumb*>(sender);
    m_opts.percent = thumb->getValue() * 100.f;
    refreshLabels();
}

void PracticeOptionsLayer::onYSlider(CCObject* sender) {
    auto thumb = static_cast<SliderThumb*>(sender);
    m_opts.y = thumb->getValue() * kMaxY;
    refreshLabels();
}

void PracticeOptionsLayer::onSpeedPrev(CCObject*) {
    m_opts.speed = cycleOverride(m_opts.speed, -1, kSpeedCount);
    refreshLabels();
}
void PracticeOptionsLayer::onSpeedNext(CCObject*) {
    m_opts.speed = cycleOverride(m_opts.speed, 1, kSpeedCount);
    refreshLabels();
}
void PracticeOptionsLayer::onSizePrev(CCObject*) {
    m_opts.size = cycleOverride(m_opts.size, -1, kSizeCount);
    refreshLabels();
}
void PracticeOptionsLayer::onSizeNext(CCObject*) {
    m_opts.size = cycleOverride(m_opts.size, 1, kSizeCount);
    refreshLabels();
}

void PracticeOptionsLayer::onOpenModeGrid(CCObject*) {
    if (m_modeGrid) m_modeGrid->setVisible(!m_modeGrid->isVisible());
}

void PracticeOptionsLayer::onTeleport(CCObject*) {
    if (teleportPlayer(m_opts)) {
        this->removeFromParentAndCleanup(true);
    }
}

void PracticeOptionsLayer::registerWithTouchDispatcher() {
    CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -128, true);
}

bool PracticeOptionsLayer::ccTouchBegan(CCTouch* touch, CCEvent* event) {
    return true; 
}
