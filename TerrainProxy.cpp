#include "TerrainProxy.h"
#include "Unit.h"

TerrainProxy::TerrainProxy(const Terrain* terrain, int posX, int posY, bool logging)
    : realTerrain(terrain), x(posX), y(posY), enableLogging(logging) {
}

std::string TerrainProxy::describeUnit(const Unit* unit) const {
    if (!unit) return "UnknownUnit";
    return unit->getRole() + "(" + std::to_string(unit->getX()) + "," + std::to_string(unit->getY()) + ")";
}

std::string TerrainProxy::getName() const {
    return realTerrain ? realTerrain->getName() : "None";
}

bool TerrainProxy::isPassable(const Unit* unit) const {
    if (!realTerrain) return false;
    bool allowed = realTerrain->isPassable(unit);
    if (enableLogging) {
        std::cout << "[TerrainProxy @ (" << x << "," << y << ") / " << realTerrain->getName()
            << "] isPassable для " << describeUnit(unit)
            << " -> " << (allowed ? "ДА" : "НЕТ") << "\n";
    }
    return allowed;
}

double TerrainProxy::getSpeedModifier(const Unit* unit) const {
    if (!realTerrain) return 0.0;
    double mod = realTerrain->getSpeedModifier(unit);
    if (enableLogging) {
        std::cout << "[TerrainProxy @ (" << x << "," << y << ") / " << realTerrain->getName()
            << "] getSpeedModifier для " << describeUnit(unit)
            << " -> " << mod << "\n";
    }
    return mod;
}

double TerrainProxy::getDefenseBonus(const Unit* unit) const {
    if (!realTerrain) return 0.0;
    double bonus = realTerrain->getDefenseBonus(unit);
    if (enableLogging) {
        std::cout << "[TerrainProxy @ (" << x << "," << y << ") / " << realTerrain->getName()
            << "] getDefenseBonus для " << describeUnit(unit)
            << " -> +" << bonus << "\n";
    }
    return bonus;
}