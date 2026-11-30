#pragma once
#include <vector>
#include <algorithm>
#include "IObserver.h"

class Unit;

class IObservable {
private:
    std::vector<IObserver*> observers;

public:
    virtual ~IObservable() = default;

    void subscribe(IObserver* obs) {
        if (!obs) return;
        if (std::find(observers.begin(), observers.end(), obs) == observers.end()) {
            observers.push_back(obs);
        }
    }

    void unsubscribe(IObserver* obs) {
        observers.erase(std::remove(observers.begin(), observers.end(), obs), observers.end());
    }

    void notifyDamaged(Unit* unit, int amount) {
        for (IObserver* obs : observers) {
            if (obs) {
                obs->onUnitDamaged(unit, amount);
            }
        }
    }

    void notifyDestroyed(Unit* unit) {
        for (IObserver* obs : observers) {
            if (obs) {
                obs->onUnitDestroyed(unit);
            }
        }
    }
};