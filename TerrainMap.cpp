#include "TerrainMap.h"
#include "Terrain.h"
#include "TerrainProxy.h"

TerrainMap::TerrainMap(int w, int h) : width(w), height(h) {
    if (w < 0 || h < 0) {
        throw std::invalid_argument("Error: negative TerrainMap size");
    }

    grid.resize(height);
    for (int y = 0; y < height; ++y) {
        grid[y].resize(width);
        for (int x = 0; x < width; ++x) {
            grid[y][x] = std::make_unique<Pole>();
        }
    }
}

void TerrainMap::setTerrain(int x, int y, std::unique_ptr<Terrain> terrain) {
    if (!isValidCoord(x, y) || !terrain) return;
    grid[y][x] = std::move(terrain);
}

TerrainProxy TerrainMap::getTerrainAt(int x, int y, bool enableLogging) const {
    if (!isValidCoord(x, y)) {
        return TerrainProxy(nullptr, x, y, enableLogging);
    }
    return TerrainProxy(grid[y][x].get(), x, y, enableLogging);
}

const Terrain* TerrainMap::getRawTerrainAt(int x, int y) const {
    if (!isValidCoord(x, y)) return nullptr;
    return grid[y][x].get();
}

int TerrainMap::getWidth() const {
    return width;
}

int TerrainMap::getHeight() const {
    return height;
}