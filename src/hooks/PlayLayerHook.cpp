#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify( AttemptResetMod, PlayLayer) {
    void togglePracticeMode(bool practiceMode) {
        PlayLayer::togglePracticeMode(practiceMode);
        // stops practice attempts from counting when toggling between modes
        if (!practiceMode) {
            m_attempts = 0;
            log::info("attempts reset");
        }
    }
};
