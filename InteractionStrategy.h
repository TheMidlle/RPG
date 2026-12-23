#pragma once
#include <memory>

class Unit;
class Base;

class IInteractionStrategy {
public:
    virtual ~IInteractionStrategy() = default;
    virtual void apply(Unit& unit) = 0;
    virtual int getValue() const { return 0; }
};

class AttackBoostStrategy : public IInteractionStrategy {
private:
    int bonusDamage;

public:
    explicit AttackBoostStrategy(int bonus = 5);
    void apply(Unit& unit) override;
    int getValue() const override;
};

class HealthRestoreStrategy : public IInteractionStrategy {
private:
    int healAmount;

public:
    explicit HealthRestoreStrategy(int amount = 15);
    void apply(Unit& unit) override;
    int getValue() const override;
};

class DamageStrategy : public IInteractionStrategy {
private:
    int damageAmount;

public:
    explicit DamageStrategy(int amount = 10);
    void apply(Unit& unit) override;
    int getValue() const override;
};

class ResourceStrategy : public IInteractionStrategy {
private:
    int resourceAmount;
    Base* targetBase;

public:
    explicit ResourceStrategy(int amount = 25, Base* base = nullptr);
    void apply(Unit& unit) override;
    int getValue() const override;
};