#pragma once

#include <memory>
#include <string>
#include <vector>
#include "GameMemento.h"

class Base;
class Unit;
class TerrainMap;
class NeutralObject;
class LoggingProxy;

class GameEngine {
public:
    GameEngine(
        std::shared_ptr<Base> base,
        std::shared_ptr<TerrainMap> map,
        std::shared_ptr<LoggingProxy> logger = nullptr
    );

    void setProgress(const GameProgressData& progress);
    const GameProgressData& getProgress() const;

    void setNeutrals(std::vector<std::shared_ptr<NeutralObject>> neutrals);
    const std::vector<std::shared_ptr<NeutralObject>>& getNeutrals() const;

    std::shared_ptr<Base> getBase() const;
    std::shared_ptr<TerrainMap> getMap() const;

    GameMemento createMemento() const;
    void restore(const GameMemento& memento);

private:
    std::shared_ptr<Base> base_;
    std::shared_ptr<TerrainMap> map_;
    std::vector<std::shared_ptr<NeutralObject>> neutrals_;
    GameProgressData progress_;
    std::shared_ptr<LoggingProxy> logger_;
};