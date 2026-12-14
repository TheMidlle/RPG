#pragma once 
#include <iostream>
#include <string>
#include "Terrain.h"

class Unit;

class TerrainProxy : public Terrain {
private:
    const Terrain* realTerrain;
    int x;
    int y;
    bool enableLogging;

    std::string describeUnit(const Unit* unit) const;

public:
    TerrainProxy(const Terrain* terrain, int posX, int posY, bool logging = true);

    std::string getName() const override;
    bool isPassable(const Unit* unit) const override;
    double getSpeedModifier(const Unit* unit) const override;
    double getDefenseBonus(const Unit* unit) const override;
};