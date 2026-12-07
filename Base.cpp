#include "IteratorGF.h"
#include "Base.h"
#include <algorithm>

Base::Base(int x, int y, int hp, int maxU, int def, int res,
    ResourceType resType, int costPerUnit)
    : posX(x), posY(y), health(std::max(0, hp)), maxUnits(std::max(0, maxU)),
    defenseLevel(std::max(0, def)), resourceType(resType),
    resources(std::max(0, res)), unitCost(std::max(0, costPerUnit)) {
}

Base::~Base() {
    for (Unit* u : activeUnits) {
        if (u) {
            u->detachObserver(this);
        }
    }
}

bool Base::canCreateUnit() const {
    return static_cast<int>(activeUnits.size()) < maxUnits && resources >= unitCost;
}

Unit* Base::createUnit(GameField& field, UnitFactory& factory, UnitRole role, int x, int y) {
    if (static_cast<int>(activeUnits.size()) >= maxUnits) {
        std::cout << "[Base] Достигнут лимит юнитов (" << maxUnits << "). Создание отменено.\n";
        return nullptr;
    }

    if (resources < unitCost) {
        std::cout << "[Base] Недостаточно ресурса (" << resourceTypeName(resourceType)
            << "): нужно " << unitCost << ", есть " << resources << ".\n";
        return nullptr;
    }

    if (x < 0 || y < 0 || x >= field.getWidth() || y >= field.getHeight()) {
        std::cout << "[Base] Некорректные координаты (" << x << ", " << y << "). Создание отменено.\n";
        return nullptr;
    }

    for (const Unit& u : field) {
        if (u.getX() == x && u.getY() == y) {
            std::cout << "[Base] Клетка (" << x << ", " << y << ") уже занята. Создание отменено.\n";
            return nullptr;
        }
    }

    auto created = factory.createUnit(role, x, y);
    if (!created) {
        return nullptr;
    }

    Unit* rawPtr = created.get();
    rawPtr->attachObserver(this);

    if (!field.addUnit(std::move(created))) {
        rawPtr->detachObserver(this);
        return nullptr;
    }

    resources -= unitCost;
    activeUnits.push_back(rawPtr);

    std::cout << "[Base] [Created] Создан юнит " << rawPtr->getRole()
        << " в (" << x << ", " << y << "). Потрачено " << unitCost
        << " (" << resourceTypeName(resourceType) << "), осталось: " << resources
        << ". Активных: " << activeUnits.size() << "/" << maxUnits << "\n";
    return rawPtr;
}

bool Base::removeUnit(Unit* unit) {
    if (!unit) return false;
    auto it = std::find(activeUnits.begin(), activeUnits.end(), unit);
    if (it == activeUnits.end()) return false;

    unit->detachObserver(this);
    activeUnits.erase(it);
    return true;
}

void Base::onUnitDestroyed(Unit* unit) {
    if (!unit) return;
    auto it = std::find(activeUnits.begin(), activeUnits.end(), unit);
    if (it != activeUnits.end()) {
        unit->detachObserver(this);
        activeUnits.erase(it);
        std::cout << "[Base] Юнит " << unit->getRole()
            << " уничтожен. Осталось активных: "
            << activeUnits.size() << "/" << maxUnits << "\n";
    }
}

void Base::onUnitDamaged(Unit* unit, int amount) {
    if (!unit) return;
    std::cout << "[Base] Лог: юнит " << unit->getRole()
        << " получил урон (" << amount << "), осталось HP: "
        << unit->getUnitHealth() << "\n";
}

void Base::takeDamage(int dmg) {
    if (dmg <= 0) return;
    int reduced = std::max(0, dmg - defenseLevel);
    health = std::max(0, health - reduced);
    std::cout << "[Base] База получила урон " << reduced
        << " (исходный " << dmg << ", защита " << defenseLevel
        << "). Текущее HP базы: " << health << "\n";
}

void Base::addResources(int amount) {
    if (amount <= 0) return;
    resources += amount;
}

int Base::getActiveUnitsCount() const { return static_cast<int>(activeUnits.size()); }
int Base::getMaxUnits() const { return maxUnits; }
int Base::getHealth() const { return health; }
int Base::getDefenseLevel() const { return defenseLevel; }
int Base::getResources() const { return resources; }
ResourceType Base::getResourceType() const { return resourceType; }
int Base::getUnitCost() const { return unitCost; }
int Base::getX() const { return posX; }
int Base::getY() const { return posY; }