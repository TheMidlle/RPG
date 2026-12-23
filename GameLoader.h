#pragma once

#include <string>
#include "GameMemento.h"

class GameLoader {
public:
    GameMemento load(const std::string& filename) const;
    GameMemento loadFromFile(const std::string& path) const;
};