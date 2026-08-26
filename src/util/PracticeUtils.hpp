#pragma once
#include <Geode/Geode.hpp>
#include <Geode/binding/PauseLayer.hpp>
#include <string>

using namespace geode::prelude;

bool isInPracticeMode();
void centerButtonMove(PauseLayer* self, std::string spriteName, float shiftX, float shiftY);
void addNewButtonRightOfRetry(PauseLayer* self, SEL_MenuHandler handler);
