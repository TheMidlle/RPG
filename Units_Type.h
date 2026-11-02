#pragma once
#include "Unit.h"

class Animal : public Unit {
public:

	Animal(int health, int armor, int attack, int startX, int startY)
		: Unit(health, armor, attack, startX, startY) {
	}

};

class UnDead : public Unit {
public:
	UnDead(int health, int armor, int attack, int startX, int startY)
		: Unit(health, armor, attack, startX, startY) {
	}

};


class Human : public Unit {
public:
	Human(int health, int armor, int attack, int startX, int startY)
		: Unit(health, armor, attack, startX, startY) {
	}

};