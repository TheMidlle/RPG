#pragma once
#include <string>
#include <vector>
#include "Building.h"

class GameField;
class Base;
class TerrainMap;

class GameMediator {
public:
    GameMediator(GameField& field, Base& base, TerrainMap& terrainMap, int& woodPool);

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

private:
    GameField& field_;
    Base& base_;
    TerrainMap& terrainMap_;
    int& woodPool_;
    std::vector<Building> buildings_;
    int nextBuildingId_ = 1;
    bool attackUpgraded_ = false;
};