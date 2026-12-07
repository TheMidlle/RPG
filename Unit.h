#pragma once

#include <iostream>
#include <memory>
#include <string>
#include "Units_Attributes.h"
#include "IObserver.h"
#include "IObservable.h"

class Unit : public IObservable {
private:
    static int nextId;
    int id;

    Health health;
    Armor armor;
    Attack attack;

    int x;
    int y;
    int tempAttackBoost = 0;

public:
    Unit(int health, int armor, int attack, int startX, int startY);
    Unit(const Unit& other);
    virtual ~Unit() = default;

    virtual std::unique_ptr<Unit> clone() const = 0;
    virtual std::string getRole() const = 0;

    void move(int newX, int newY);
    void takeDamage(int damage);
    void addHeal(int heal);

    void addTempAttackBoost(int amount);
    int getTempAttackBoost() const;
    int getTotalAttack() const;

    bool isAlive() const;
    int getId() const;
    int getX() const;
    int getY() const;
    int getUnitHealth() const;

    void attachObserver(IObserver* obs);
    void detachObserver(IObserver* obs);
    void notifyDestroyed();
};