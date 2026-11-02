#include <iostream>
#include <algorithm>
#include "Unit.h"


Unit::Unit(int health, int armor, int attack, int startX, int startY) 
	: health(health), armor(armor), attack(attack), x(startX), y(startY) {}

void Unit::move(int newX, int newY) {
	x = newX;
	y = newY;
}

void Unit::takeDamage(int damage) {

	health.decreaseHealth(attack.calculateDamage(armor, damage));

}

void Unit::addHeal(int heal) {
	health.increaseHealth(heal);
}

bool Unit::isAlive() const { return health.getHealth() != 0; }
int Unit::getUnitHealth() const { return health.getHealth(); }
int Unit::getX() const { return x; }
int Unit::getY() const { return y; }