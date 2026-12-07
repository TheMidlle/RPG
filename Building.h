#pragma once
#include <string>

struct Building {
    int id = 0;
    std::string type;
    std::string faction;
    int x = 0;
    int y = 0;
    int level = 1;
};