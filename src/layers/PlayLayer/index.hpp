#pragma once

#include "../../handlers/death-tracker/index.hpp"
#include "../../handlers/settings/index.hpp"
#include "../../utils/index.hpp"
#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(SNBPlayLayer, PlayLayer) {
    struct Fields {
        int m_from = 0;
        bool m_waitingForDelay = false;
        std::unordered_map<int, int> m_actualBestRuns;

        bool m_noclipDetected = false;
        bool m_speedhackDetected = false;
        CCObject *m_lastDeathObject = nullptr;

        bool m_isNewBestTo100 = false;
        int m_newBestTo100From = 0;

        std::optional<std::chrono::steady_clock::time_point> speedhackCompare;
        std::deque<double> realTimeHistory;
        std::deque<double> gameTimeHistory;
        double rollingRealSum = 0;
        double rollingGameSum = 0;
        double currentTimeWarp = 1;

        bool didGameStartThisFrame = false;
    };

    static void onModify(auto &self) {
        (void)self.setHookPriorityPre("PlayLayer::destroyPlayer", Priority::First);
    }
    bool init(GJGameLevel *level, bool dontCreateObjects);
    void destroyPlayer(PlayerObject *player, GameObject *object);
    void resetLevel();
    void levelComplete();
    void delayedResetLevel();
    void delayedResetLevelReal();
    void startGame();
    bool isCheating();

    void postUpdate(float dt);
    void checkDelta(float delta);
    void updateTimeWarp(float timeWarp);
};