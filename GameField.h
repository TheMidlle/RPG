#pragma once
#include <iostream>
#include <vector> 
#include <memory>
#include <stdexcept>
#include "Unit.h"
#include "Factories.h"

class IteratorGF;
class ConstIteratorGF;

class GameField {
private:
    int width = 0;
    int height = 0;
    int countUnits = 0;
    int maxCountUnits = 0;

    std::vector<std::vector<std::unique_ptr<Unit>>> field;

    bool isValidCoord(int x, int y) const {
        return x >= 0 && x < width && y >= 0 && y < height;
    }

public:
    GameField(int w, int h, int maxUnit);
    ~GameField() = default;

    GameField(const GameField& other);
    GameField& operator=(const GameField& other);

    GameField(GameField&& other) noexcept;
    GameField& operator=(GameField&& other) noexcept;

    bool addUnit(std::unique_ptr<Unit> unit);
    bool spawnUnit(UnitFactory& factory, UnitRole role, int x, int y);
    bool moveUnit(int fromX, int fromY, int toX, int toY);
    bool removeUnit(int x, int y);

    Unit* getUnit(int x, int y);
    const Unit* getUnit(int x, int y) const;

    void clear();
    int getCountUnits() const;
    int getMaxCountUnits() const;
    bool isClear() const;
    int getWidth() const;
    int getHeight() const;

    IteratorGF begin();
    IteratorGF end();

    ConstIteratorGF begin() const;
    ConstIteratorGF end() const;
};