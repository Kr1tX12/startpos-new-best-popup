#include "../../utils/index.hpp"
#include <Geode/Geode.hpp>

using namespace geode::prelude;

struct DeathTrackerMetadata {
    std::vector<std::string> linkedLevels;
};

struct DeathTrackerLevelData {
    std::unordered_map<int, int> bestRuns;
};

namespace DeathTracker {
std::filesystem::path getLevelPath(const std::string &levelID);
std::optional<DeathTrackerLevelData> getLevelData(const std::string &levelID);
std::optional<DeathTrackerMetadata> getLevelMetadata(const std::string &levelID);
std::optional<DeathTrackerLevelData> getFullLevelData(const std::string &levelID);
};