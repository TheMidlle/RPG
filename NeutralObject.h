#pragma once
#include <memory>
#include <string>
#include "InteractionStrategy.h"

class Unit;
class Base;

class NeutralObject {
protected:
    int x = 0;
    int y = 0;
    std::shared_ptr<IInteractionStrategy> strategy;

public:
    NeutralObject(int posX, int posY, std::shared_ptr<IInteractionStrategy> strat);
    virtual ~NeutralObject() = default;

    virtual std::string getName() const = 0;
    virtual void interact(Unit& unit);

    void setStrategy(std::shared_ptr<IInteractionStrategy> strat);
    std::shared_ptr<IInteractionStrategy> getStrategy() const;

    int getX() const;
    int getY() const;
};

class TreasureChest : public NeutralObject {
private:
    bool collected = false;

public:
    TreasureChest(int posX, int posY, int resources = 25, Base* base = nullptr);
    std::string getName() const override;
    void interact(Unit& unit) override;
};

class Trap : public NeutralObject {
public:
    Trap(int posX, int posY, int damage = 12);
    std::string getName() const override;
};

class Altar : public NeutralObject {
public:
    Altar(int posX, int posY);
    std::string getName() const override;
    void interact(Unit& unit) override;

private:
    std::shared_ptr<IInteractionStrategy> resolveStrategy(const Unit& unit) const;
};

class EnergySource : public NeutralObject {
private:
    bool used = false;

public:
    EnergySource(int posX, int posY, int healAmount = 20);
    std::string getName() const override;
    void interact(Unit& unit) override;
};

Unit& operator+(Unit& unit, TreasureChest& chest);
Unit& operator-(Unit& unit, Trap& trap);
Unit& operator*(Unit& unit, Altar& altar);
Unit& operator/(Unit& unit, EnergySource& source);