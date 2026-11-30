#pragma once
#include <string>

class Unit;

class Terrain {
public:
    virtual ~Terrain() = default;

    virtual std::string getName() const = 0;
    virtual bool isPassable(const Unit* unit) const = 0;
    virtual double getSpeedModifier(const Unit* unit) const = 0;
    virtual double getDefenseBonus(const Unit* unit) const = 0;
};

class Forest : public Terrain {
public:
    std::string getName() const override;
    bool isPassable(const Unit* unit) const override;
    double getSpeedModifier(const Unit* unit) const override;
    double getDefenseBonus(const Unit* unit) const override;
};

class Pole : public Terrain {
public:
    std::string getName() const override;
    bool isPassable(const Unit* unit) const override;
    double getSpeedModifier(const Unit* unit) const override;
    double getDefenseBonus(const Unit* unit) const override;
};

class Water : public Terrain {
public:
    std::string getName() const override;
    bool isPassable(const Unit* unit) const override;
    double getSpeedModifier(const Unit* unit) const override;
    double getDefenseBonus(const Unit* unit) const override;
};

class Swamp : public Terrain {
public:
    std::string getName() const override;
    bool isPassable(const Unit* unit) const override;
    double getSpeedModifier(const Unit* unit) const override;
    double getDefenseBonus(const Unit* unit) const override;
};