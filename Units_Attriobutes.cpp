#include <iostream>
#include <algorithm>
#include "Units_Attributes.h"


Health::Health(int v) {
	(v > 0) ? value = v : value = 1;
}

int Health::getHealth() const{ return value; }

void Health::decreaseHealth(int h) {

	if (h < 0) { throw std::invalid_argument("Error: negative damage 2"); }
	value = (value - h > 0) ? value - h : 0;

}

void Health::increaseHealth(int h) {

	if (h < 0) { throw std::invalid_argument("Error: negative heal"); }
	value += h;

}

bool Health::isZero() { return (value > 0) ? true : false; }




Armor::Armor(int armorVal) : value(std::max(0, armorVal)) {}

int Armor::getArmor() const { return value; }

int Armor::reduceDamage(int damage) {

	if (damage < 0) { throw std::invalid_argument("Error: negative damage 1"); }
	return std::max(damage - value, 0);

}


Attack::Attack(int damage) : value(std::max(damage, 0)) {}

int Attack::getAttack() const { return (value); }

int Attack::calculateDamage(Armor& target, int damage) const { return target.reduceDamage(damage); }
