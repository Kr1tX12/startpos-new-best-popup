#pragma once

#include "../handlers/settings/index.hpp"
#include <Geode/Geode.hpp>
#include <Geode/loader/Dispatch.hpp>
#include <cvolton.level-id-api/EditorIDs.hpp>


using namespace geode::prelude;

namespace Utils {
float getActualProgress(GJBaseGameLayer *game);
std::string getLevelID(GJGameLevel *level);
void replace(std::string &str, std::string key, std::string value);
std::string formatLabel(int from, int to);
}