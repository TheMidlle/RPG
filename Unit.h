#pragma once

#include <iostream>
#include "Units_Attributes.h"


class Unit {
private:

	Health health;
	Armor armor;
	Attack attack;

	int x;
	int y;

public:

	Unit(int health, int armor, int attack, int startX, int startY);

	virtual ~Unit() = default;

	virtual std::unique_ptr<Unit> clone() const = 0;
	virtual std::string getRole() const = 0;

	void move(int newX, int newY);

	void takeDamage(int damage);
	
	void addHeal(int heal);

	bool isAlive() const;
	int getX() const;
	int getY() const;
	int getUnitHealth() const;

};