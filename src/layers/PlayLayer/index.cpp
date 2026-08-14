#include "index.hpp"

void SNBPlayLayer::onModify(auto &self) {
    (void)self.setHookPriorityPre("PlayLayer::destroyPlayer", Priority::First);
}

bool SNBPlayLayer::init(GJGameLevel *level, bool useReplay, bool dontCreateObjects) {
    if (!PlayLayer::init(level, useReplay, dontCreateObjects))
        return false;

    auto levelData = DeathTracker::getFullLevelData(Utils::getLevelID(this->m_level));
    if (levelData) {
        m_fields->m_actualBestRuns = levelData->bestRuns;
    }

    Settings::load();

    return true;
};

void SNBPlayLayer::delayedResetLevelReal() {
    m_fields->m_waitingForDelay = false;
    PlayLayer::delayedResetLevel();
}

void SNBPlayLayer::resetLevel() {
    if (m_fields->m_waitingForDelay)
        return;

    PlayLayer::resetLevel();

    m_fields->realTimeHistory.clear();
    m_fields->gameTimeHistory.clear();
    m_fields->rollingRealSum = 0;
    m_fields->rollingGameSum = 0;
    m_fields->speedhackCompare = std::nullopt;

    m_fields->m_from = std::floor(Utils::getActualProgress(this));

    m_fields->m_noclipDetected = false;
    m_fields->m_speedhackDetected = false;
    m_fields->m_lastDeathObject = nullptr;
};

void SNBPlayLayer::destroyPlayer(PlayerObject *player, GameObject *object) {
    PlayLayer::destroyPlayer(player, object);

    m_fields->realTimeHistory.clear();
    m_fields->gameTimeHistory.clear();
    m_fields->rollingRealSum = 0;
    m_fields->rollingGameSum = 0;
    m_fields->speedhackCompare = std::nullopt;

    if (!m_fields->m_lastDeathObject)
        m_fields->m_lastDeathObject = object;

    if (!m_fields->m_noclipDetected && !player->m_isDead && m_fields->m_lastDeathObject != static_cast<CCObject *>(object) && !m_levelEndAnimationStarted) {
        m_fields->m_noclipDetected = true;
        return;
    }

    if (m_fields->m_noclipDetected || m_fields->m_speedhackDetected || m_isIgnoreDamageEnabled || m_ignoreDamage)
        return;

    if (m_isPlatformer || !player->m_isDead || m_fields->m_from == 0) {
        return;
    }

    bool autoRetry = GameManager::get()->getGameVariable("0026");

    if (!autoRetry)
        return;

    int to = std::floor(Utils::getActualProgress(this));

    bool isBestRun = to > m_fields->m_actualBestRuns[m_fields->m_from];

    if (!isBestRun)
        return;

    m_fields->m_actualBestRuns[m_fields->m_from] = to;

    auto winSize = CCDirector::sharedDirector()->getWinSize();

    auto popupContainer = CCNode::create();

    popupContainer->setScale(0);
    popupContainer->setPosition({winSize.width / 2, winSize.height / 2 + 20});
    popupContainer->setID("startpos-new-best-popup"_spr);

    this->addChild(popupContainer, 10);

    auto labelText = fmt::format(
        fmt::runtime(Settings::labelTemplate),
        fmt::arg("from", m_fields->m_from),
        fmt::arg("to", to));

    auto label = CCLabelBMFont::create(labelText.c_str(), "bigFont.fnt");
    label->setAnchorPoint({0.5, 1});
    label->setScale(1.1f);

    popupContainer->addChild(label);

    auto newBestSprite = CCSprite::createWithSpriteFrameName("GJ_newBest_001.png");
    newBestSprite->setAnchorPoint({0.5, 0});

    popupContainer->addChild(newBestSprite);

    m_fields->m_waitingForDelay = true;

    auto sequence = CCSequence::create(
        CCEaseBackOut::create(CCScaleTo::create(0.3f, 1)),
        CCDelayTime::create(Settings::popupDuration),
        CCSpawn::create(
            CCScaleTo::create(0.15f, 0),
            CCFadeOut::create(0.15f),
            nullptr),
        CCCallFunc::create(popupContainer, callfunc_selector(CCNode::removeFromParent)),
        CCCallFunc::create(this, callfunc_selector(SNBPlayLayer::delayedResetLevelReal)),
        nullptr);

    popupContainer->runAction(sequence);
};

// copied speedhack noclip detection from death tracker чтобы всё совпадало

void SNBPlayLayer::startGame() {
    PlayLayer::startGame();

    m_fields->didGameStartThisFrame = true;
}

void SNBPlayLayer::postUpdate(float dt) {
    checkDelta(dt);
    PlayLayer::postUpdate(dt);
}

void SNBPlayLayer::checkDelta(float delta) {
    if (m_player1->m_isDead || m_isPaused)
        return;

    auto now = std::chrono::steady_clock::now();

    if (!m_fields->speedhackCompare.has_value()) {
        m_fields->speedhackCompare = now;
        return;
    }

    std::chrono::duration<double> realElapsed = now - m_fields->speedhackCompare.value();
    m_fields->speedhackCompare = now;

    auto gameDt = static_cast<double>(delta);
    auto realDt = realElapsed.count();

    if (realDt > 0.2)
        return;

    m_fields->rollingRealSum += realDt;
    m_fields->rollingGameSum += gameDt;
    m_fields->realTimeHistory.push_back(realDt);
    m_fields->gameTimeHistory.push_back(gameDt);

    size_t maxSamples = 120;
    if (m_fields->realTimeHistory.size() > maxSamples) {
        m_fields->rollingRealSum -= m_fields->realTimeHistory.front();
        m_fields->rollingGameSum -= m_fields->gameTimeHistory.front();
        m_fields->realTimeHistory.pop_front();
        m_fields->gameTimeHistory.pop_front();
    }

    if (m_fields->realTimeHistory.size() >= 30 && m_fields->rollingGameSum != 0) {
        auto currentRatio = m_fields->rollingGameSum / m_fields->rollingRealSum;
        auto expectedRatio = m_fields->currentTimeWarp;

        if (std::abs(currentRatio - expectedRatio) > 0.05) {
            if (!m_fields->m_speedhackDetected && !m_fields->didGameStartThisFrame) {
                m_fields->m_speedhackDetected = true;
            }
        }

        m_fields->didGameStartThisFrame = false;
    }
}

void SNBPlayLayer::updateTimeWarp(float timeWarp) {
    PlayLayer::updateTimeWarp(timeWarp);

    m_fields->currentTimeWarp = timeWarp;

    m_fields->realTimeHistory.clear();
    m_fields->gameTimeHistory.clear();
    m_fields->rollingRealSum = 0;
    m_fields->rollingGameSum = 0;
}