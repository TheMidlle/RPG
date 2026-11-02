#pragma once
#include <iostream>
#include <algorithm>

class Health {
private:

	int value;

public:

	explicit Health(int v);

	int getHealth() const;

	void decreaseHealth(int h);

	void increaseHealth(int h);

	bool isZero();

};

class Armor {
private:

	int value;

public:
	explicit Armor(int armorVal);

	int getArmor() const;

	int reduceDamage(int damage);

};

class Attack {
private:

	int value;

public:

	explicit Attack(int damage);

	int getAttack() const;

	int calculateDamage(Armor& target, int damage) const;

};