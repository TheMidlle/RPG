#include "GameField.h"
#include "IteratorGF.h"

GameField::GameField(int w, int h, int maxUnit)
    : width(w), height(h), countUnits(0), maxCountUnits(maxUnit)
{
    if (w < 0 || h < 0 || maxUnit < 0) {
        throw std::invalid_argument("Error: negative size or max units");
    }

    field.resize(height);
    for (int y = 0; y < height; ++y) {
        field[y].resize(width);
    }
}

GameField::GameField(const GameField& other)
    : width(other.width),
    height(other.height),
    countUnits(other.countUnits),
    maxCountUnits(other.maxCountUnits)
{
    field.resize(height);
    for (int y = 0; y < height; ++y) {
        field[y].resize(width);
        for (int x = 0; x < width; ++x) {
            if (other.field[y][x] != nullptr) {
                field[y][x] = other.field[y][x]->clone();
            }
            else {
                field[y][x] = nullptr;
            }
        }
    }
}

GameField& GameField::operator=(const GameField& other) {
    if (this == &other) {
        return *this;
    }

    std::vector<std::vector<std::unique_ptr<Unit>>> newField(other.height);
    for (int y = 0; y < other.height; ++y) {
        newField[y].resize(other.width);
        for (int x = 0; x < other.width; ++x) {
            if (other.field[y][x] != nullptr) {
                newField[y][x] = other.field[y][x]->clone();
            }
        }
    }

    width = other.width;
    height = other.height;
    maxCountUnits = other.maxCountUnits;
    countUnits = other.countUnits;
    field = std::move(newField);

    return *this;
}

GameField::GameField(GameField&& other) noexcept
    : width(other.width),
    height(other.height),
    countUnits(other.countUnits),
    maxCountUnits(other.maxCountUnits),
    field(std::move(other.field))
{
    other.width = 0;
    other.height = 0;
    other.maxCountUnits = 0;
    other.countUnits = 0;
}

GameField& GameField::operator=(GameField&& other) noexcept {
    if (this == &other) {
        return *this;
    }

    width = other.width;
    height = other.height;
    maxCountUnits = other.maxCountUnits;
    countUnits = other.countUnits;
    field = std::move(other.field);

    other.width = 0;
    other.height = 0;
    other.maxCountUnits = 0;
    other.countUnits = 0;

    return *this;
}

bool GameField::addUnit(std::unique_ptr<Unit> unit) {
    if (!unit) return false;

    int x = unit->getX();
    int y = unit->getY();

    if (countUnits >= maxCountUnits) return false;
    if (!isValidCoord(x, y)) return false;
    if (field[y][x] != nullptr) return false;

    field[y][x] = std::move(unit);
    countUnits++;
    return true;
}

bool GameField::spawnUnit(UnitFactory& factory, UnitRole role, int x, int y) {
    auto newUnit = factory.createUnit(role, x, y);
    if (!newUnit) return false;
    return addUnit(std::move(newUnit));
}

bool GameField::moveUnit(int fromX, int fromY, int toX, int toY) {
    if (!isValidCoord(fromX, fromY) || !isValidCoord(toX, toY)) {
        return false;
    }

    if (field[fromY][fromX] == nullptr) return false;
    if (fromX == toX && fromY == toY) return true;
    if (field[toY][toX] != nullptr) return false;

    field[fromY][fromX]->move(toX, toY);
    field[toY][toX] = std::move(field[fromY][fromX]);

    return true;
}

bool GameField::removeUnit(int x, int y) {
    if (!isValidCoord(x, y)) return false;
    if (field[y][x] == nullptr) return false;

    field[y][x] = nullptr;
    countUnits--;
    return true;
}

Unit* GameField::getUnit(int x, int y) {
    if (!isValidCoord(x, y)) return nullptr;
    return field[y][x].get();
}

const Unit* GameField::getUnit(int x, int y) const {
    if (!isValidCoord(x, y)) return nullptr;
    return field[y][x].get();
}

int GameField::getCountUnits() const { return countUnits; }
int GameField::getMaxCountUnits() const { return maxCountUnits; }
int GameField::getWidth() const { return width; }
int GameField::getHeight() const { return height; }

bool GameField::isClear() const {
    return countUnits == 0;
}

void GameField::clear() {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            field[y][x] = nullptr;
        }
    }
    countUnits = 0;
}

IteratorGF GameField::begin() {
    return IteratorGF(*this, 0, 0);
}

IteratorGF GameField::end() {
    return IteratorGF(*this, 0, height);
}