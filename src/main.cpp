#include <Geode/Geode.hpp>

using namespace geode::prelude;

// hooks live in src/hooks, they register themselves via $modify
$on_mod(Loaded) {
    log::info("startingExperiments loaded");
}
