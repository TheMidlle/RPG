#pragma once
class Unit;

class IObserver {
public:
    virtual ~IObserver() = default;

    virtual void onUnitDestroyed(Unit* unit) = 0;
    virtual void onUnitDamaged(Unit* unit, int amount) = 0;
};