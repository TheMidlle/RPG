#pragma once

#include <string>
#include <vector>

struct UnitData {
    int id = 0;
    std::string role;
    int x = 0;
    int y = 0;
    int hp = 0;
    int atk = 0;
    int armor = 0;
};

struct BuildingData {
    int id = 0;
    std::string type;
    std::string owner = "Player";
    int x = 0;
    int y = 0;
    int level = 1;
    int health = 100;
    int buildProgress = 100;
};

struct BaseData {
    int hp = 0;
    int maxHp = 0;
    int x = 0;
    int y = 0;
    int resources = 0;
    std::vector<BuildingData> buildings;
};

struct MapData {
    int width = 0;
    int height = 0;
    std::vector<std::string> tiles;
};

struct NeutralObjectData {
    int id = 0;
    std::string type;
    int x = 0;
    int y = 0;
    bool used = false;
    int value = 0;
};

struct GameProgressData {
    int turn = 0;
    int score = 0;
    int resources = 0;
    std::string currentResearch;
    int researchProgress = 0;
    std::vector<std::string> productionQueue;
    std::vector<std::string> activeMissions;
};