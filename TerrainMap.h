#pragma once
#include <vector>
#include <memory>
#include <string>
#include <stdexcept>
#include "Terrain.h"
#include "TerrainProxy.h"
#include "ILogger.h"

class TerrainMap {
private:
    int width = 0;
    int height = 0;
    std::vector<std::vector<std::unique_ptr<Terrain>>> grid;
    std::shared_ptr<ILogger> logger_;

    bool isValidCoord(int x, int y) const {
        return x >= 0 && x < width && y >= 0 && y < height;
    }

public:
    TerrainMap(int w, int h);

    void setLogger(std::shared_ptr<ILogger> logger);
    void setTerrain(int x, int y, std::unique_ptr<Terrain> terrain);
    TerrainProxy getTerrainAt(int x, int y, bool enableLogging = true) const;
    const Terrain* getRawTerrainAt(int x, int y) const;

    std::vector<std::string> exportTiles() const;
    void importTiles(int w, int h, const std::vector<std::string>& tiles);

    int getWidth() const;
    int getHeight() const;
};