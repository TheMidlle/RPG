#pragma once

#include <string>
#include "GameMemento.h"

class GameEngine;

class GameSaver {
public:
    void save(const GameEngine& engine, const std::string& filename) const;
    void saveToFile(const std::string& path, const GameMemento& memento) const;
};