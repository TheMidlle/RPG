#include "GameField.h"
#include "IteratorGF.h"



GameField::GameField(GameField&& other) noexcept  //Перемещение
    : width(other.width),
    height(other.height),
    maxCountUnits(other.maxCountUnits),
    countUnits(other.countUnits),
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

GameField::GameField(const GameField& other) //дип копирование
    : width(other.width),
    height(other.height),
    maxCountUnits(other.maxCountUnits),
    countUnits(other.countUnits)
{
    field.resize(height);

    for (size_t y = 0; y < height; ++y) {
        field[y].resize(width);
        for (size_t x = 0; x < width; ++x) {
            // Если в оригинале клетка занята — вызываем clone()
            if (other.field[y][x] != nullptr) {
                field[y][x] = other.field[y][x]->clone();
            }
            else {
                field[y][x] = nullptr;
            }
        }
    }
}

GameField& GameField::operator=(const GameField& other){ 

    if (this == &other) {
        return *this;
    } 

    width = other.width;
    height = other.height;
    maxCountUnits = other.maxCountUnits;
    countUnits = other.countUnits;
    
    field.clear();
    field.resize(height);
    for (size_t y = 0; y < height; ++y) {
        field[y].resize(width);
        for (size_t x = 0; x < width; ++x) {
            if (other.field[y][x] != nullptr) {
                field[y][x] = other.field[y][x]->clone();
            }
            else {
                field[y][x] = nullptr;
            }
        }
    }
    return *this;
}

GameField::GameField(int w, int h, int maxUnit) {
    if (w < 0 or h < 0) { throw std::invalid_argument("Error: negative size"); }

    width = w;
    height = h;
    maxCountUnits = maxUnit;

    field.resize(height);
    for (int y = 0; y < height; ++y) {
        field[y].resize(width);
    }
}

bool GameField::addUnit(std::unique_ptr<Unit> unit) {
	int x = unit->getX();
	int y = unit->getY();

	if (countUnits >= maxCountUnits) { return false; }

	if (x > width or y > height) { return false; }
		
	if (field[x][y] != nullptr) { return false; }

	field[x][y] = std::move(unit);
	countUnits++;
	return true;
}

bool GameField::spawnUnit(UnitFactory& factory, UnitRole role, int x, int y) {
    
    auto newUnit = factory.createUnit(role, x, y);

    return addUnit(std::move(newUnit));
}

bool GameField::moveUnit(int fromX, int fromY, int toX, int toY) {
    if (!(fromX <= width and fromX >= 0 and fromY <= height and fromY >= 0)) {
        if (!(toX <= width and toX >= 0 and toY <= height and toY >= 0)) { return false; }
    }

    if (field[fromX][fromY] == nullptr) { return false; }
    if (field[toX][toY] != nullptr) { return false; }

    if (fromX == toX and fromY == toY) {
        return true;
    }

    field[fromX][fromY]->move(toX, toY);
    field[toY][toX] = std::move(field[fromY][fromX]);

    return true;
}

bool GameField::removeUnit(int x, int y) {
    if (!(x <= width and x >= 0 and y <= height and y >= 0)) { return false; }
    if (field[x][y] == nullptr) { return true; }

    field[x][y]= nullptr;
    countUnits--;
}

Unit* GameField::getUnit(int x, int y) const{
    return field[x][y].get();
}

int GameField::getCountUnits() const { return countUnits; }

bool GameField::isClear() const {
    for (int i(0); i < width; i++) {
        for (int g(0); g < height; g++) {
            if (field[i][g] != nullptr) {
                return false;
            }
        }
    }
    return true;
}

void GameField::clear() {
    for (int i(0); i < width; i++) {
        for (int g(0); g < height; g++) {
            field[i][g] = nullptr;
        }
    }
}

int GameField::getWidth() const { return width; }
int GameField::getHeight() const { return height; }

IteratorGF GameField::begin() {
   
    return IteratorGF(*this, 0, 0);
}

IteratorGF GameField::end() {
    
    return IteratorGF(*this, 0, height);
}