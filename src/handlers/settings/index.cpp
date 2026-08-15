#include "index.hpp"

void Settings::load() {
    modEnabled = Mod::get()->getSettingValue<bool>("mod-enabled");
    labelTemplate = Mod::get()->getSettingValue<std::string>("label-template");
    popupDuration = Mod::get()->getSettingValue<float>("popup-duration");
    minimumRequired = Mod::get()->getSettingValue<int>("minimum-required");
    showInPractice = Mod::get()->getSettingValue<bool>("show-in-practice");
}