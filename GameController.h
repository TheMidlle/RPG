#pragma once
#include <memory>
#include <vector>
#include <string>
#include "Base.h"
#include "GameField.h"
#include "TerrainMap.h"
#include "Factories.h"
#include "NeutralObject.h"

class GameController {
private:
    Base& base;
    GameField& field;
    TerrainMap& terrainMap;
    std::vector<std::shared_ptr<NeutralObject>> neutralObjects;

public:
    GameController(Base& gameBase, GameField& gameField, TerrainMap& map);

    void addNeutralObject(std::shared_ptr<NeutralObject> obj);
    Unit* spawnUnitAt(UnitFactory& factory, UnitRole role, int x, int y);
    bool moveUnitWithTerrainCheck(int fromX, int fromY, int toX, int toY, bool logProxy = true);

    void renderMap(const std::string& title = "", bool withLegend = false) const;

    Base& getBase();
    const Base& getBase() const;
    GameField& getField();
    const GameField& getField() const;
    TerrainMap& getTerrainMap();
    const TerrainMap& getTerrainMap() const;
    const std::vector<std::shared_ptr<NeutralObject>>& getNeutralObjects() const;
};