#pragma once
#include "IObserver.h"
#include "GameField.h"
#include "Factories.h"
#include "ILogger.h"
#include <memory>
#include <ostream>
#include <vector>
#include <string>
#include <iostream>

enum class ResourceType {
    Mana,   // Мертвецы
    Gold,   // Люди
    Meat    // Животные
};

inline std::string resourceTypeName(ResourceType type) {
    switch (type) {
    case ResourceType::Mana: return "мана";
    case ResourceType::Gold: return "золото";
    case ResourceType::Meat: return "мясо";
    default: return "ресурсы";
    }
}

class Base : public IObserver {
private:
    int posX, posY;
    int health;
    int maxUnits;
    int defenseLevel;
    ResourceType resourceType;
    int resources;
    int unitCost;

    std::vector<Unit*> activeUnits;
    std::shared_ptr<ILogger> logger_;

public:
    Base(int x, int y, int hp, int maxU, int def, int res,
        ResourceType resType = ResourceType::Gold, int costPerUnit = 10);
    ~Base() override;

    void setLogger(std::shared_ptr<ILogger> logger);

    bool canCreateUnit() const;
    Unit* createUnit(GameField& field, UnitFactory& factory, UnitRole role, int x, int y);
    bool removeUnit(Unit* unit);

    void onUnitDestroyed(Unit* unit) override;
    void onUnitDamaged(Unit* unit, int amount) override;

    void takeDamage(int dmg);
    void addResources(int amount);

    int getActiveUnitsCount() const;
    int getMaxUnits() const;
    int getHealth() const;
    int getDefenseLevel() const;
    int getResources() const;
    ResourceType getResourceType() const;
    int getUnitCost() const;
    int getX() const;
    int getY() const;

    static Base parse(const std::string& line);
};

std::ostream& operator<<(std::ostream& os, const Base& base);