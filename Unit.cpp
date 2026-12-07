#include <iostream>
#include <algorithm>
#include "Unit.h"
#include "IObserver.h"

int Unit::nextId = 1;

Unit::Unit(int health, int armor, int attack, int startX, int startY)
    : id(nextId++), health(health), armor(armor), attack(attack), x(startX), y(startY) {
}

Unit::Unit(const Unit& other)
    : IObservable(),
    id(nextId++),
    health(other.health),
    armor(other.armor),
    attack(other.attack),
    x(other.x),
    y(other.y),
    tempAttackBoost(other.tempAttackBoost) {
}

void Unit::move(int newX, int newY) {
    x = newX;
    y = newY;
}

void Unit::takeDamage(int damage) {
    if (damage < 0) {
        return;
    }

    int before = health.getHealth();
    int reducedDamage = armor.reduceDamage(damage);
    health.decreaseHealth(reducedDamage);

    int after = health.getHealth();
    int actualLoss = std::max(0, before - after);

    if (actualLoss > 0) {
        notifyDamaged(this, actualLoss);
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
int Unit::getId() const { return id; }
int Unit::getX() const { return x; }
int Unit::getY() const { return y; }
int Unit::getUnitHealth() const { return health.getHealth(); }

void Unit::attachObserver(IObserver* obs) {
    if (obs) {
        subscribe(obs);
    }
}

void Unit::detachObserver(IObserver* obs) {
    if (obs) {
        unsubscribe(obs);
    }
}

void Unit::notifyDestroyed() {
    IObservable::notifyDestroyed(this);
}