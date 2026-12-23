#include <iostream>
#include <algorithm>
#include <sstream>
#include <stdexcept>
#include "Unit.h"
#include "IObserver.h"

int Unit::nextId = 1;

Unit::Unit(int health, int armor, int attack, int startX, int startY)
    : id(nextId++), health(health), armor(armor), attack(attack), x(startX), y(startY) {
}

Unit::Unit(const Unit& other)
    : IObservable(),
    id(other.id),
    health(other.health),
    armor(other.armor),
    attack(other.attack),
    x(other.x),
    y(other.y),
    tempAttackBoost(other.tempAttackBoost),
    logger_(other.logger_) {
}

void Unit::setLogger(std::shared_ptr<ILogger> logger) {
    logger_ = std::move(logger);
}

void Unit::move(int newX, int newY) {
    int oldX = x;
    int oldY = y;
    x = newX;
    y = newY;
    if (logger_) {
        logger_->log(LogEvent(
            LogLevel::INFO,
            "UNIT:" + getRole(),
            getRole() + " (ID=" + std::to_string(id) + ") moved from (" +
            std::to_string(oldX) + "," + std::to_string(oldY) + ") to (" +
            std::to_string(x) + "," + std::to_string(y) + ")"
        ));
    }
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

    if (logger_ && actualLoss > 0) {
        logger_->log(LogEvent(
            LogLevel::INFO,
            "UNIT:" + getRole(),
            getRole() + " (ID=" + std::to_string(id) + ") took " +
            std::to_string(actualLoss) + " damage, HP: " + std::to_string(after)
        ));
    }

    if (actualLoss > 0) {
        notifyDamaged(this, actualLoss);
    }

    if (after == 0) {
        if (logger_) {
            logger_->log(LogEvent(
                LogLevel::ALERT,
                "UNIT:" + getRole(),
                getRole() + " (ID=" + std::to_string(id) + ") destroyed!"
            ));
        }
        notifyDestroyed();
    }
}

void Unit::addHeal(int heal) {
    health.increaseHealth(heal);
    if (logger_) {
        logger_->log(LogEvent(
            LogLevel::INFO,
            "UNIT:" + getRole(),
            getRole() + " (ID=" + std::to_string(id) + ") healed +" +
            std::to_string(heal) + ", HP: " + std::to_string(health.getHealth())
        ));
    }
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
void Unit::setId(int newId) { id = newId; }
int Unit::getX() const { return x; }
int Unit::getY() const { return y; }
int Unit::getUnitHealth() const { return health.getHealth(); }
int Unit::getUnitArmor() const { return armor.getArmor(); }

int Unit::getHp() const { return health.getHealth(); }
void Unit::setHp(int hp) {
    health = Health(hp > 0 ? hp : 1);
    if (hp <= 0) {
        health.decreaseHealth(health.getHealth());
    }
}

int Unit::getAtk() const { return attack.getAttack(); }
void Unit::setAtk(int atk) { attack = Attack(atk); }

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

std::string Unit::parseInfo(const std::string& line) {
    if (line.rfind("Unit[", 0) != 0 || line.back() != ']') {
        throw std::invalid_argument("Ошибка разбора строки Unit: " + line);
    }
    return line.substr(5, line.size() - 6);
}

std::ostream& operator<<(std::ostream& os, const Unit& unit) {
    os << "Unit[id=" << unit.getId()
        << ",role=" << unit.getRole()
        << ",hp=" << unit.getUnitHealth()
        << ",atk=" << unit.getTotalAttack()
        << ",pos=(" << unit.getX() << "," << unit.getY() << ")]";
    return os;
}