#pragma once

#include <memory>
#include <string>
#include <vector>
#include "LoggingProxy.h"
#include "LogEvent.h"
#include "Factories.h"

class GameField;
class Unit;

enum class ResourceType {
    Wood,
    Gold,
    Stone
};

inline std::string resourceTypeName(ResourceType type) {
    switch (type) {
    case ResourceType::Wood:  return "Wood";
    case ResourceType::Gold:  return "Gold";
    case ResourceType::Stone: return "Stone";
    default:                  return "Wood";
    }
}

class Base {
public:
    Base(int hp, int x, int y, std::shared_ptr<LoggingProxy> logger = nullptr);
    ~Base();

    void setLogger(std::shared_ptr<LoggingProxy> logger);

    int getHp() const;
    int getMaxHp() const;
    int getX() const;
    int getY() const;
    bool isDestroyed() const;

    ResourceType getResourceType() const;
    int getResources() const;
    void addResources(int amount);
    bool spendResources(int amount);

    void takeDamage(int amount);
    void heal(int amount);

    std::shared_ptr<Unit> createUnit(const std::string& role, int id, int x, int y);
    Unit* createUnit(GameField& field, UnitFactory& factory, UnitRole role, int x, int y);
    const std::vector<std::shared_ptr<Unit>>& getUnits() const;

private:
    int hp_;
    int maxHp_;
    int x_;
    int y_;
    ResourceType resourceType_ = ResourceType::Wood;
    int resources_ = 0;
    std::vector<std::shared_ptr<Unit>> units_;
    std::shared_ptr<LoggingProxy> logger_;

    void logEvent(LogLevel level, const std::string& message);
};