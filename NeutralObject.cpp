#include "NeutralObject.h"
#include "Unit.h"
#include "Units_Type.h"
#include "Base.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

NeutralObject::NeutralObject(int posX, int posY, std::shared_ptr<IInteractionStrategy> strat)
    : x(posX), y(posY), strategy(std::move(strat)) {
}

void NeutralObject::setLogger(std::shared_ptr<ILogger> logger) {
    logger_ = std::move(logger);
}

int NeutralObject::getId() const { return id_; }
void NeutralObject::setId(int id) { id_ = id; }
std::string NeutralObject::getType() const { return getName(); }
bool NeutralObject::isUsed() const { return used_; }
void NeutralObject::setUsed(bool used) { used_ = used; }

void NeutralObject::interact(Unit& unit) {
    if (!strategy) {
        std::cout << "[NeutralObject:" << getName() << " @ (" << x << "," << y << ")] Нет стратегии\n";
        return;
    }
    if (logger_) {
        std::ostringstream msg;
        msg << *this << " activated by " << unit;
        logger_->log(LogEvent(LogLevel::INFO, "ENV", msg.str()));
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

std::string NeutralObject::parseInfo(const std::string& line) {
    if (line.rfind("NeutralObject[", 0) != 0 || line.back() != ']') {
        throw std::invalid_argument("Ошибка разбора строки NeutralObject: " + line);
    }
    return line.substr(14, line.size() - 15);
}

std::ostream& operator<<(std::ostream& os, const NeutralObject& obj) {
    os << "NeutralObject[name=" << obj.getName()
        << ",pos=(" << obj.getX() << "," << obj.getY() << ")]";
    return os;
}

TreasureChest::TreasureChest(int posX, int posY, int resources, Base* base)
    : NeutralObject(posX, posY, std::make_shared<ResourceStrategy>(resources, base)) {
}

std::string TreasureChest::getName() const {
    return "TreasureChest";
}

void TreasureChest::setUsed(bool used) {
    NeutralObject::setUsed(used);
    collected = used;
}

void TreasureChest::interact(Unit& unit) {
    if (collected) {
        std::cout << "[TreasureChest @ (" << x << "," << y << ")] Уже собран, повторно награда не выдаётся\n";
        return;
    }
    collected = true;
    used_ = true;
    NeutralObject::interact(unit);
}

Trap::Trap(int posX, int posY, int damage)
    : NeutralObject(posX, posY, std::make_shared<DamageStrategy>(damage)) {
}

std::string Trap::getName() const {
    return "Trap";
}

Altar::Altar(int posX, int posY, int defaultBoost)
    : NeutralObject(posX, posY, std::make_shared<AttackBoostStrategy>(defaultBoost)),
    defaultBoost_(defaultBoost) {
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
    return std::make_shared<AttackBoostStrategy>(defaultBoost_);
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

void EnergySource::setUsed(bool isUsed) {
    NeutralObject::setUsed(isUsed);
    used = isUsed;
}

void EnergySource::interact(Unit& unit) {
    if (used) {
        std::cout << "[EnergySource @ (" << x << "," << y << ")] Энергия уже исчерпана\n";
        return;
    }
    used = true;
    used_ = true;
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