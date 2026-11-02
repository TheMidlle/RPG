#pragma once
#include <iostream>
#include <memory>
#include "Unit.h"

enum class UnitRole {
    Wolf, Bear, Zombie, Skeleton, Swordsman, Archer
};

class UnitFactory {

public:

    virtual ~UnitFactory() = default;

    virtual std::unique_ptr<Unit> createUnit(UnitRole type, int x, int y) = 0;

};

class AnimalFactory : public UnitFactory {
public:
    std::unique_ptr<Unit> createUnit(UnitRole type, int x, int y) override;
};

class UndeadFactory : public UnitFactory {
public:
    std::unique_ptr<Unit> createUnit(UnitRole type, int x, int y) override;
};

class HumanFactory : public UnitFactory {
public:
    std::unique_ptr<Unit> createUnit(UnitRole type, int x, int y) override;
};