#include "Terrain.h"
#include "Unit.h"
#include "Units_Type.h"

namespace {
    bool isHuman(const Unit* unit) {
        return unit && dynamic_cast<const Human*>(unit) != nullptr;
    }

    bool isUnDead(const Unit* unit) {
        return unit && dynamic_cast<const UnDead*>(unit) != nullptr;
    }

    bool isAnimal(const Unit* unit) {
        return unit && dynamic_cast<const Animal*>(unit) != nullptr;
    }
}

std::string Forest::getName() const {
    return "Forest";
}

bool Forest::isPassable(const Unit* unit) const {
    (void)unit;
    return true;
}

double Forest::getSpeedModifier(const Unit* unit) const {
    if (isHuman(unit)) {
        return 0.7;
    }
    return 1.0;
}

double Forest::getDefenseBonus(const Unit* unit) const {
    (void)unit;
    return 2.0;
}

std::string Pole::getName() const {
    return "Field";
}

bool Pole::isPassable(const Unit* unit) const {
    (void)unit;
    return true;
}

double Pole::getSpeedModifier(const Unit* unit) const {
    if (isUnDead(unit)) {
        return 0.4;
    }
    return 1.0;
}

double Pole::getDefenseBonus(const Unit* unit) const {
    (void)unit;
    return 0.0;
}

std::string Water::getName() const {
    return "Water";
}

bool Water::isPassable(const Unit* unit) const {
    return isUnDead(unit) || isHuman(unit);
}

double Water::getSpeedModifier(const Unit* unit) const {
    (void)unit;
    return 0.5;
}

double Water::getDefenseBonus(const Unit* unit) const {
    (void)unit;
    return 0.0;
}

std::string Swamp::getName() const {
    return "Swamp";
}

bool Swamp::isPassable(const Unit* unit) const {

    (void)unit;
    return true;
}

double Swamp::getSpeedModifier(const Unit* unit) const {
    if (isUnDead(unit) || isHuman(unit)) {
        return 0.5;
    }
    if (isAnimal(unit)) {
        return 0.7;
    }
    return 1.0;
}

double Swamp::getDefenseBonus(const Unit* unit) const {
    (void)unit;
    return 0.0;
}