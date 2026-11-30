#include <Geode/Geode.hpp>
#include <Geode/modify/EndLevelLayer.hpp>
#include "../PlayLayer/index.hpp"
#include "../../utils/index.hpp"

using namespace geode::prelude;

class $modify(SNBEndLevelLayer, EndLevelLayer) {
    void customSetup();
    static void onModify(auto& self);
};