#include "index.hpp"

void SNBEndLevelLayer::onModify(auto &self) {
    (void)self.setHookPriorityPost("EndLevelLayer::customSetup", Priority::Late);
}

void SNBEndLevelLayer::customSetup() {
    EndLevelLayer::customSetup();

    auto playLayer = static_cast<SNBPlayLayer *>(this->m_playLayer);

    if (!playLayer || !playLayer->m_fields->m_isNewBestTo100)
        return;

    auto mainLayer = this->getChildByID("main-layer");

    if (!mainLayer)
        return;

    auto endTitle = typeinfo_cast<CCSprite *>(mainLayer->getChildByID("level-complete-text"));

    if (!endTitle)
        return;

    if (auto frame = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_newBest_001.png")) {
        endTitle->setDisplayFrame(frame);
    }
}