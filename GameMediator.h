#pragma once

#include <memory>
#include <string>
#include <vector>
#include "Building.h"
#include "GameEngine.h"
#include "GameSaver.h"
#include "GameLoader.h"
#include "LoggingProxy.h"
#include "LogEvent.h"

class GameField;
class Base;
class TerrainMap;

class GameMediator {
public:
    struct BalanceConfig {
        int buildingCost = 30;
        int researchCost = 40;
        int attackUpgradeBoost = 3;
        int healAmount = 15;
        int defaultResourceGain = 15;
    };

    GameMediator(
        std::shared_ptr<GameEngine> engine,
        std::shared_ptr<LoggingProxy> logger = nullptr
    );
    GameMediator(
        GameField& field,
        Base& base,
        TerrainMap& terrainMap,
        int& woodPool,
        std::shared_ptr<LoggingProxy> logger = nullptr
    );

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

    void saveGame(const std::string& path);
    void loadGame(const std::string& path);
    std::string saveCommand(const std::string& path = "savegame.sav");
    std::string loadCommand(const std::string& path = "savegame.sav");
    void setEngine(std::shared_ptr<GameEngine> engine);
    std::shared_ptr<GameEngine> getEngine() const;

    void setBalanceConfig(const BalanceConfig& config);
    const BalanceConfig& getBalanceConfig() const;

    void syncFieldFromBase();
    void syncIdCounters();

private:
    std::shared_ptr<GameEngine> engine_;
    GameField* field_ = nullptr;
    Base* base_ = nullptr;
    TerrainMap* terrainMap_ = nullptr;
    int* woodPool_ = nullptr;
    std::shared_ptr<LoggingProxy> logger_;
    GameSaver saver_;
    GameLoader loader_;
    BalanceConfig balance_;
    std::vector<Building> buildings_;
    int nextUnitId_ = 2;
    int nextBuildingId_ = 1;
    bool attackUpgraded_ = false;
};