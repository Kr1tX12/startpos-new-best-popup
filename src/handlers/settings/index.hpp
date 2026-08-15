#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

namespace Settings {
inline bool modEnabled;
inline std::string labelTemplate;
inline float popupDuration;
inline int minimumRequired;
inline bool showInPractice;
void load();
}