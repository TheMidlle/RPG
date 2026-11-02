#pragma once
#include <iostream>
#include <vector> 
#include "Unit.h"
#include "Factories.h"
#include "IteratorGF.h"

class IteratorGF;

class GameField {

private:

	int width, height;

	int countUnits = 0, maxCountUnits;

	std::vector < std::vector<std::unique_ptr < Unit > > > field;

public:

	GameField(int w, int h, int maxUnit);

	~GameField() = default;

	GameField(const GameField& other);

	GameField& operator=(const GameField& other);

	GameField(GameField&& other) noexcept;

	GameField& operator=(GameField&& other) noexcept;

	bool addUnit(std::unique_ptr<Unit>); //

	bool spawnUnit(UnitFactory& factory, UnitRole type, int x, int y);//

	bool moveUnit(int fromX, int fromY, int toX, int toY); //

	bool removeUnit(int x, int y); //

	Unit* getUnit(int x, int y) const; //

	void clear();
	int getCountUnits() const; //
	bool isClear() const; //
	int getWidth() const; //
	int getHeight() const; //

	IteratorGF begin(); //
	IteratorGF end(); //
};