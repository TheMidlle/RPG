#pragma once
#include <memory>
#include <string>
#include <vector>
#include "Building.h"
#include "LoggingProxy.h"

class GameField;
class Base;
class TerrainMap;

class GameMediator {
public:
    GameMediator(GameField& field, Base& base, TerrainMap& terrainMap, int& woodPool,
        std::shared_ptr<LoggingProxy> logger = nullptr);

    std::string createUnit(const std::string& role, int x, int y);
    std::string moveUnit(int unitId, int toX, int toY);
    std::string attack(int attackerId, int targetId);
    std::string collectResource(int unitId, int sourceId);
    std::string heal(int healerId, int targetId);

    std::string buildBuilding(const std::string& buildingType, int x, int y);
    std::string research(const std::string& upgradeName);
    std::string distributeResources(const std::string& resourceName, const std::string& targetName, int amount);
    std::string produceUnit(const std::string& role, int buildingId);
    std::string getStats(const std::string& scope = "all") const;

    std::string setLoggerMode(const std::string& type, const std::string& filename = "game_log.json");
    std::string setLogFormat(const std::string& formatType);

private:
    GameField& field_;
    Base& base_;
    TerrainMap& terrainMap_;
    int& woodPool_;
    std::shared_ptr<LoggingProxy> logger_;
    std::vector<Building> buildings_;
    int nextBuildingId_ = 1;
    bool attackUpgraded_ = false;
};