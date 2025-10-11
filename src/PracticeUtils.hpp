#pragma once
using namespace geode::prelude;


class ExtraButtonMod;
bool isInPracticeMode();
void centerButtonMove(PauseLayer* self, std::string spriteName, float shiftX, float shiftY);
void addNewButtonRightOfRetry(PauseLayer* self, SEL_MenuHandler handler);
