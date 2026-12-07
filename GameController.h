#pragma once

#include <memory>
#include <vector>
#include "Base.h"
#include "GameField.h"
#include "IteratorGF.h"
#include "TerrainMap.h"
#include "NeutralObject.h"
#include "Factories.h"

class GameController {
public:
    GameController(Base& base, GameField& field, TerrainMap& terrainMap);
    ~GameController() = default;

    Base& getBase();
    GameField& getField();
    TerrainMap& getTerrainMap();
    std::vector<std::shared_ptr<NeutralObject>>& getNeutralObjects();

    bool spawnUnitAt(UnitFactory& factory, UnitRole role, int x, int y);
    bool moveUnitWithTerrainCheck(int fromX, int fromY, int toX, int toY);
    void addNeutralObject(std::shared_ptr<NeutralObject> obj);
    void renderMap();

private:
    Base& base;
    GameField& field;
    TerrainMap& terrainMap;
    std::vector<std::shared_ptr<NeutralObject>> neutralObjects;
};