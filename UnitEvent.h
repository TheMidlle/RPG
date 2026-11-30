#pragma once
#include <string>

enum class UnitEventType {
    Created,
    Damaged,
    Destroyed
};

class Unit;

struct UnitEvent {
    UnitEventType type;
    const Unit* unit = nullptr;
    int amount = 0;
};