#include "index.hpp"

asp::fs::Path DeathTracker::getLevelPath(const std::string &levelID) {
    return Mod::get()->getSaveDir().parent().value() / "elohmrow.death_tracker" / "levels" / levelID;
}

std::optional<DeathTrackerLevelData> DeathTracker::getLevelData(const std::string &levelID) {
    auto levelDataPath = getLevelPath(levelID) / "general.dt";

    auto res = file::readJson(levelDataPath);

    if (!res.isOk())
        return std::nullopt;

    auto data = res.unwrap();
    DeathTrackerLevelData finalResult;

    if (data.contains("runs") && data["runs"].isObject()) {

        auto const &runs = data["runs"];

        if (runs.contains("entries") && runs["entries"].isArray()) {
            // New death tracker
            for (auto const &entry : runs["entries"]) {
                if (!entry.isObject())
                    continue;

                auto startRes = entry["startUnits"].asInt();
                auto endRes = entry["endUnits"].asInt();

                if (!startRes.ok() || !endRes.ok())
                    continue;

                int runFrom = startRes.unwrap() / 1000000;
                int runTo = endRes.unwrap() / 1000000;

                if (runTo > finalResult.bestRuns[runFrom]) {
                    finalResult.bestRuns[runFrom] = runTo;
                }
            }
        } else {
            // Old death tracker
            for (auto const &[run, _] : runs) {
                int runFrom;
                int runTo;

                if (std::sscanf(run.c_str(), "%d-%d", &runFrom, &runTo) == 2 && runTo > finalResult.bestRuns[runFrom]) {
                    finalResult.bestRuns[runFrom] = runTo;
                }
            }
        }
    }

    return finalResult;
}

std::optional<DeathTrackerMetadata> DeathTracker::getLevelMetadata(const std::string &levelID) {
    auto metadataPath = getLevelPath(levelID) / "metadata";

    auto metadataRes = file::readJson(metadataPath);

    if (!metadataRes.isOk()) {
        return std::nullopt;
    }

    auto metadata = metadataRes.unwrap();

    if (metadata.contains("LinkedLevels") && metadata["LinkedLevels"].isArray()) {
        auto linkedLevelsResult = metadata["LinkedLevels"].asArray();

        if (!linkedLevelsResult.isOk())
            return std::nullopt;

        auto linkedLevels = linkedLevelsResult.unwrap();

        DeathTrackerMetadata result;
        for (const auto &value : linkedLevels) {
            if (auto id = value.asString()) {
                result.linkedLevels.push_back(id.unwrap());
            }
        }
        return result;
    }

    return std::nullopt;
}

DeathTrackerLevelData DeathTracker::getFullLevelData(const std::string &levelID) {
    std::vector<std::string> allLevelsIDs;

    if (auto metadata = getLevelMetadata(levelID)) {
        allLevelsIDs = metadata->linkedLevels;
    }

    allLevelsIDs.push_back(levelID);

    DeathTrackerLevelData result;

    for (const auto &linkedLevelID : allLevelsIDs) {
        auto levelData = getLevelData(linkedLevelID);

        if (!levelData)
            continue;

        for (const auto &[from, to] : levelData->bestRuns) {
            if (to > result.bestRuns[from]) {
                result.bestRuns[from] = to;
            }
        }
    }

    return result;
}