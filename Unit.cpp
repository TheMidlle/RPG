#include <iostream>
#include <algorithm>
#include "Unit.h"
#include "IObserver.h"

Unit::Unit(int health, int armor, int attack, int startX, int startY)
    : health(health), armor(armor), attack(attack), x(startX), y(startY) {
}

void Unit::move(int newX, int newY) {
    x = newX;
    y = newY;
}

void Unit::takeDamage(int damage) {
    int before = health.getHealth();
    health.decreaseHealth(attack.calculateDamage(armor, damage));
    int after = health.getHealth();
    int actualLoss = std::max(0, before - after);

    if (actualLoss > 0) {
        notifyDamaged(this, actualLoss);
        if (observer && observer != nullptr) {
            // Если observer не был подписан через subscribe, не дублируем лишний раз
        }
    }

    if (after == 0) {
        notifyDestroyed();
    }
}

void Unit::addHeal(int heal) {
    health.increaseHealth(heal);
}

void Unit::addTempAttackBoost(int amount) {
    if (amount > 0) {
        tempAttackBoost += amount;
    }
}

int Unit::getTempAttackBoost() const {
    return tempAttackBoost;
}

int Unit::getTotalAttack() const {
    return attack.getAttack() + tempAttackBoost;
}

bool Unit::isAlive() const { return health.getHealth() != 0; }
int Unit::getUnitHealth() const { return health.getHealth(); }
int Unit::getX() const { return x; }
int Unit::getY() const { return y; }

void Unit::attachObserver(IObserver* obs) {
    observer = obs;
    subscribe(obs);
}

void Unit::detachObserver() {
    if (observer) {
        unsubscribe(observer);
        observer = nullptr;
    }
}

void Unit::notifyDestroyed() {
    IObservable::notifyDestroyed(this);
}