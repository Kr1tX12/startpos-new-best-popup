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
    if (level->m_levelType == GJLevelType::Editor) {
        const auto editorID = std::to_string(EditorIDs::getID(level));

        return editorID + "-editor";
    }

    auto levelID = std::to_string(level->m_levelID.value());

    if (level->m_levelType == GJLevelType::Main) {
        return levelID + "-local";
    }

    if (level->m_dailyID > 0)
        return levelID + "-daily";
    else if (level->m_gauntletLevel)
        return levelID + "-gauntlet";

    return levelID;
};

void Utils::replace(std::string &str, std::string key, std::string value) {
    size_t pos = 0;

    while ((pos = str.find(key, pos)) != std::string::npos) {
        str.replace(pos, key.size(), value);
        pos += value.size();
    }
}

std::string Utils::formatLabel(int from, int to) {
    auto result = Settings::labelTemplate;

    replace(result, "{from}", std::to_string(from));
    replace(result, "{to}", std::to_string(to));

    return result;
}