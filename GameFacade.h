#pragma once
#include <memory>
#include <string>
#include <vector>
#include "GameMediator.h"
#include "Handler.h"
#include "LoggingProxy.h"

class GameField;
class Base;
class TerrainMap;

class GameFacade {
public:
    GameFacade(GameField& field, Base& base, TerrainMap& terrainMap, int& woodPool);

    std::string processInput(const std::string& input);
    std::shared_ptr<LoggingProxy> getLogger() const;
    void setEngine(std::shared_ptr<GameEngine> engine);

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
    std::string saveGame(const std::string& filename);
    std::string loadGame(const std::string& filename);

private:
    void initHandlers();

    std::shared_ptr<LoggingProxy> logger_;
    GameMediator mediator_;
    std::vector<std::unique_ptr<Handler>> handlers_;
    Handler* firstHandler_ = nullptr;
};