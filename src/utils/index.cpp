#include "index.hpp"

float Utils::getActualProgress(GJBaseGameLayer *game) {
    float percent;

    if (game->m_level->m_timestamp > 0) {
        percent = (game->m_gameState.m_levelTime * 240.0f) /
                  game->m_level->m_timestamp * 100.0f;
    } else {
        percent = game->m_player1->getPositionX() / game->m_levelLength * 100.0f;
    }

    return std::clamp(percent, 0.0f, 100.0f);
};

std::string Utils::getLevelID(GJGameLevel *level) {
    auto levelID = std::to_string(level->m_levelID.value());

    switch (level->m_levelType) {
    case GJLevelType::Default:
    case GJLevelType::SearchResult:
    case GJLevelType::Saved:
        if (level->m_dailyID > 0)
            return levelID + "-daily";
        else if (level->m_gauntletLevel)
            return levelID + "-gauntlet";

        return levelID;
    case GJLevelType::Editor: {
        const auto editorID = std::to_string(EditorIDs::getID(level));

        return editorID + "-editor";
    }
    case GJLevelType::Main:
        return levelID + "-local";
    }

    return levelID;
};