#include "index.hpp"

void Settings::load() {
    labelTemplate = Mod::get()->getSettingValue<std::string>("label-template");
    popupDuration = Mod::get()->getSettingValue<float>("popup-duration");
}