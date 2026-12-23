#include "InteractionStrategy.h"
#include "Unit.h"
#include "Base.h"
#include <iostream>
#include <algorithm>

AttackBoostStrategy::AttackBoostStrategy(int bonus)
    : bonusDamage(std::max(0, bonus)) {
}

int AttackBoostStrategy::getValue() const {
    return bonusDamage;
}

void AttackBoostStrategy::apply(Unit& unit) {
    unit.addTempAttackBoost(bonusDamage);
    std::cout << "[Strategy:AttackBoost] " << unit.getRole()
        << " получает +" << bonusDamage << " к атаке (текущий бонус: +"
        << unit.getTempAttackBoost() << ")\n";
}

HealthRestoreStrategy::HealthRestoreStrategy(int amount)
    : healAmount(std::max(0, amount)) {
}

int HealthRestoreStrategy::getValue() const {
    return healAmount;
}

void HealthRestoreStrategy::apply(Unit& unit) {
    unit.addHeal(healAmount);
    std::cout << "[Strategy:HealthRestore] " << unit.getRole()
        << " восстанавливает +" << healAmount << " HP (текущее HP: "
        << unit.getUnitHealth() << ")\n";
}

DamageStrategy::DamageStrategy(int amount)
    : damageAmount(std::max(0, amount)) {
}

int DamageStrategy::getValue() const {
    return damageAmount;
}

void DamageStrategy::apply(Unit& unit) {
    std::cout << "[Strategy:Damage] " << unit.getRole()
        << " попадает под урон " << damageAmount << "\n";
    unit.takeDamage(damageAmount);
}

ResourceStrategy::ResourceStrategy(int amount, Base* base)
    : resourceAmount(std::max(0, amount)), targetBase(base) {
}

int ResourceStrategy::getValue() const {
    return resourceAmount;
}

void ResourceStrategy::apply(Unit& unit) {
    if (targetBase) {
        targetBase->addResources(resourceAmount);
        std::cout << "[Strategy:Resource] " << unit.getRole()
            << " собрал +" << resourceAmount << " ("
            << resourceTypeName(targetBase->getResourceType()) << ")"
            << " -> всего у базы: " << targetBase->getResources() << "\n";
    }
    else {
        std::cout << "[Strategy:Resource] " << unit.getRole()
            << " собрал +" << resourceAmount << " ресурсов\n";
    }
}