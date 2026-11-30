#include "GameController.h"
#include "Renderer.h"
#include "Unit.h"
#include <iostream>

GameController::GameController(Base& gameBase, GameField& gameField, TerrainMap& map)
    : base(gameBase), field(gameField), terrainMap(map) {
}

void GameController::addNeutralObject(std::shared_ptr<NeutralObject> obj) {
    if (obj) {
        neutralObjects.push_back(std::move(obj));
    }
}

Unit* GameController::spawnUnitAt(UnitFactory& factory, UnitRole role, int x, int y) {
    return base.createUnit(field, factory, role, x, y);
}

bool GameController::moveUnitWithTerrainCheck(int fromX, int fromY, int toX, int toY, bool logProxy) {
    Unit* unit = field.getUnit(fromX, fromY);
    if (!unit) {
        std::cout << "[Controller] В клетке (" << fromX << ", " << fromY << ") нет юнита.\n";
        return false;
    }

    if (field.getUnit(toX, toY) != nullptr) {
        std::cout << "[Controller] Клетка (" << toX << ", " << toY << ") уже занята.\n";
        return false;
    }

    TerrainProxy proxy = terrainMap.getTerrainAt(toX, toY, logProxy);
    if (!proxy.isPassable(unit)) {
        std::cout << "[Controller] Перемещение " << unit->getRole()
            << " в (" << toX << ", " << toY << ") [" << proxy.getName()
            << "] запрещено.\n";
        return false;
    }

    double speedMod = proxy.getSpeedModifier(unit);
    double defBonus = proxy.getDefenseBonus(unit);

    if (!field.moveUnit(fromX, fromY, toX, toY)) {
        return false;
    }

    std::cout << "[Controller] " << unit->getRole() << " перемещён в (" << toX << ", " << toY
        << ") [" << proxy.getName() << "] | модификатор скорости: " << speedMod
        << " | бонус защиты: +" << defBonus << "\n";
    return true;
}

void GameController::renderMap(const std::string& title, bool withLegend) const {
    Renderer renderer(true);
    renderer.render(field, terrainMap, neutralObjects, &base, title);
    if (withLegend) {
        renderer.printLegend();
    }
}

Base& GameController::getBase() { return base; }
const Base& GameController::getBase() const { return base; }
GameField& GameController::getField() { return field; }
const GameField& GameController::getField() const { return field; }
TerrainMap& GameController::getTerrainMap() { return terrainMap; }
const TerrainMap& GameController::getTerrainMap() const { return terrainMap; }
const std::vector<std::shared_ptr<NeutralObject>>& GameController::getNeutralObjects() const {
    return neutralObjects;
}