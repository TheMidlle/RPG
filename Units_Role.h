#pragma once
#include <memory>
#include <string>
#include "Units_Type.h"

class Wolf : public Animal {
public:
	Wolf(int x, int y) : Animal(10, 1, 1, x, y) {}

	std::unique_ptr<Unit> clone() const override {
		return std::make_unique<Wolf>(*this);
	}

	std::string getRole() const override {
		return "Wolf";
	}
};

class Bear : public Animal {
public:
	Bear(int x, int y) : Animal(1, 1, 1, x, y) {}

	std::unique_ptr<Unit> clone() const override {
		return std::make_unique<Bear>(*this);
	}

	std::string getRole() const override {
		return "Bear";
	}
};

class Zombie : public UnDead {
public:
	Zombie(int x, int y) : UnDead(1, 1, 1, x, y) {}

	std::unique_ptr<Unit> clone() const override {
		return std::make_unique<Zombie>(*this);
	}

	std::string getRole() const override {
		return "Zombie";
	}
};

class Skeleton : public UnDead {
public:
	Skeleton(int x, int y) : UnDead(1, 1, 1, x, y) {}

	std::unique_ptr<Unit> clone() const override {
		return std::make_unique<Skeleton>(*this);
	}

	std::string getRole() const override {
		return "Skeleton";
	}
};

class Swordsman : public Human {
public:
	Swordsman(int x, int y) : Human(1, 1, 1, x, y) {}

	std::unique_ptr<Unit> clone() const override {
		return std::make_unique<Swordsman>(*this);
	}

	std::string getRole() const override {
		return "Swordsman";
	}
};

class Archer : public Human {
public:
	Archer(int x, int y) : Human(1, 1, 1, x, y) {}

	std::unique_ptr<Unit> clone() const override {
		return std::make_unique<Archer>(*this);
	}

	std::string getRole() const override {
		return "Archer";
	}
};