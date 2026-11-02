#pragma once
#include "GameField.h"

class GameField;

class IteratorGF {

private:

	GameField& field;
	int x;
	int y;

	void findNext();

public:

	IteratorGF(GameField& f, size_t startX, size_t startY);

	bool operator==(const IteratorGF& other) const;
	IteratorGF& operator++();
	Unit& operator*() const;
};