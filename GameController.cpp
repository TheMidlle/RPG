#include "GameController.h"
#include "TerrainProxy.h"
#include "Unit.h"
#include <iostream>
#include <utility>

GameController::GameController(Base& base, GameField& field, TerrainMap& terrainMap)
    : base(base), field(field), terrainMap(terrainMap) {
}

Base& GameController::getBase() {
    return base;
}

GameField& GameController::getField() {
    return field;
}

TerrainMap& GameController::getTerrainMap() {
    return terrainMap;
}

std::vector<std::shared_ptr<NeutralObject>>& GameController::getNeutralObjects() {
    return neutralObjects;
}

bool GameController::spawnUnitAt(UnitFactory& factory, UnitRole role, int x, int y) {
    return base.createUnit(field, factory, role, x, y) != nullptr;
}

bool GameController::moveUnitWithTerrainCheck(int fromX, int fromY, int toX, int toY) {
    Unit* unit = nullptr;
    for (Unit& u : field) {
        if (u.getX() == fromX && u.getY() == fromY) {
            unit = &u;
            break;
        }
    }
    if (!unit) {
        return false;
    }

    TerrainProxy proxy = terrainMap.getTerrainAt(toX, toY, true);
    if (!proxy.isPassable(unit)) {
        return false;
    }

    return field.moveUnit(fromX, fromY, toX, toY);
}

void GameController::addNeutralObject(std::shared_ptr<NeutralObject> obj) {
    if (obj) {
        neutralObjects.push_back(std::move(obj));
    }
}

void GameController::renderMap() {
    for (Unit& u : field) {
        TerrainProxy proxy = terrainMap.getTerrainAt(u.getX(), u.getY(), false);
        std::cout << u.getRole() << " (" << u.getX() << "," << u.getY()
            << ") на " << proxy.getName() << "\n";
    }
}