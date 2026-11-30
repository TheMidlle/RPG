#pragma once
#include <string>
#include <vector>
#include <memory>
#include "GameField.h"
#include "TerrainMap.h"
#include "NeutralObject.h"
#include "Base.h"

class Renderer {
private:
    bool useColors;

    std::string colorWrap(const std::string& symbol, const char* ansiCode) const;
    std::string terrainGlyph(const std::string& terrainName) const;
    std::string neutralGlyph(const NeutralObject& obj) const;
    std::string unitGlyph(const Unit& unit) const;

public:
    explicit Renderer(bool enableColors = true);

    void render(
        const GameField& field,
        const TerrainMap& terrainMap,
        const std::vector<std::shared_ptr<NeutralObject>>& neutrals,
        const Base* base = nullptr,
        const std::string& title = ""
    ) const;

    void printLegend() const;
};