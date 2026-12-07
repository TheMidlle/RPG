#include "NeutralObject.h"
#include "Unit.h"
#include "Units_Type.h"
#include "Base.h"
#include <iostream>

NeutralObject::NeutralObject(int posX, int posY, std::shared_ptr<IInteractionStrategy> strat)
    : x(posX), y(posY), strategy(std::move(strat)) {
}

void NeutralObject::interact(Unit& unit) {
    if (!strategy) {
        std::cout << "[NeutralObject:" << getName() << " @ (" << x << "," << y << ")] Нет стратегии\n";
        return;
    }
    std::cout << "[NeutralObject:" << getName() << " @ (" << x << "," << y << ")] Взаимодействие с "
        << unit.getRole() << "\n";
    strategy->apply(unit);
}

void NeutralObject::setStrategy(std::shared_ptr<IInteractionStrategy> strat) {
    strategy = std::move(strat);
}

std::shared_ptr<IInteractionStrategy> NeutralObject::getStrategy() const {
    return strategy;
}

int NeutralObject::getX() const { return x; }
int NeutralObject::getY() const { return y; }

TreasureChest::TreasureChest(int posX, int posY, int resources, Base* base)
    : NeutralObject(posX, posY, std::make_shared<ResourceStrategy>(resources, base)) {
}

std::string TreasureChest::getName() const {
    return "TreasureChest";
}

void TreasureChest::interact(Unit& unit) {
    if (collected) {
        std::cout << "[TreasureChest @ (" << x << "," << y << ")] Уже собран, повторно награда не выдаётся\n";
        return;
    }
    collected = true;
    NeutralObject::interact(unit);
}

Trap::Trap(int posX, int posY, int damage)
    : NeutralObject(posX, posY, std::make_shared<DamageStrategy>(damage)) {
}

std::string Trap::getName() const {
    return "Trap";
}

Altar::Altar(int posX, int posY)
    : NeutralObject(posX, posY, std::make_shared<AttackBoostStrategy>(5)) {
}

std::string Altar::getName() const {
    return "Altar";
}

std::shared_ptr<IInteractionStrategy> Altar::resolveStrategy(const Unit& unit) const {
    if (dynamic_cast<const Human*>(&unit) != nullptr) {
        return std::make_shared<AttackBoostStrategy>(6);
    }
    if (dynamic_cast<const UnDead*>(&unit) != nullptr) {
        return std::make_shared<HealthRestoreStrategy>(15);
    }
    if (dynamic_cast<const Animal*>(&unit) != nullptr) {
        return std::make_shared<AttackBoostStrategy>(4);
    }
    return std::make_shared<AttackBoostStrategy>(5);
}

void Altar::interact(Unit& unit) {
    strategy = resolveStrategy(unit);
    NeutralObject::interact(unit);
}

EnergySource::EnergySource(int posX, int posY, int healAmount)
    : NeutralObject(posX, posY, std::make_shared<HealthRestoreStrategy>(healAmount)) {
}

std::string EnergySource::getName() const {
    return "EnergySource";
}

void EnergySource::interact(Unit& unit) {
    if (used) {
        std::cout << "[EnergySource @ (" << x << "," << y << ")] Энергия уже исчерпана\n";
        return;
    }
    used = true;
    NeutralObject::interact(unit);
}

Unit& operator+(Unit& unit, TreasureChest& chest) {
    chest.interact(unit);
    return unit;
}

Unit& operator-(Unit& unit, Trap& trap) {
    trap.interact(unit);
    return unit;
}

Unit& operator*(Unit& unit, Altar& altar) {
    altar.interact(unit);
    return unit;
}

Unit& operator/(Unit& unit, EnergySource& source) {
    source.interact(unit);
    return unit;
}