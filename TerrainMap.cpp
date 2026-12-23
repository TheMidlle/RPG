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

void TerrainMap::setLogger(std::shared_ptr<ILogger> logger) {
    logger_ = std::move(logger);
}

void TerrainMap::setTerrain(int x, int y, std::unique_ptr<Terrain> terrain) {
    if (!isValidCoord(x, y) || !terrain) return;
    std::string newName = terrain->getName();
    grid[y][x] = std::move(terrain);
    if (logger_) {
        logger_->log(LogEvent(
            LogLevel::INFO,
            "ENV",
            "Terrain changed at (" + std::to_string(x) + "," + std::to_string(y) + ") to " + newName
        ));
    }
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

std::vector<std::string> TerrainMap::exportTiles() const {
    std::vector<std::string> out;
    out.reserve(static_cast<size_t>(width) * static_cast<size_t>(height));
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            out.push_back(grid[y][x] ? grid[y][x]->getName() : "Field");
        }
    }
    return out;
}

void TerrainMap::importTiles(int w, int h, const std::vector<std::string>& tiles) {
    if (w < 0 || h < 0) {
        throw std::invalid_argument("Error: negative TerrainMap size");
    }
    width = w;
    height = h;
    grid.resize(height);
    for (int y = 0; y < height; ++y) {
        grid[y].resize(width);
        for (int x = 0; x < width; ++x) {
            size_t idx = static_cast<size_t>(y) * static_cast<size_t>(width) + static_cast<size_t>(x);
            std::string name = (idx < tiles.size()) ? tiles[idx] : "Field";
            if (name == "Forest")      grid[y][x] = std::make_unique<Forest>();
            else if (name == "Water")  grid[y][x] = std::make_unique<Water>();
            else if (name == "Swamp")  grid[y][x] = std::make_unique<Swamp>();
            else                       grid[y][x] = std::make_unique<Pole>();
        }
    }
}

int TerrainMap::getWidth() const {
    return width;
}

int TerrainMap::getHeight() const {
    return height;
}