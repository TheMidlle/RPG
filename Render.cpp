#include "Renderer.h"
#include "Unit.h"
#include <iostream>

namespace {
    constexpr const char* RESET = "\033[0m";
    constexpr const char* DARK_GREEN = "\033[2;32m";
    constexpr const char* DARK_BLUE = "\033[2;34m";
    constexpr const char* LIGHT_BLUE = "\033[94m";
    constexpr const char* CYAN = "\033[36m";
    constexpr const char* YELLOW = "\033[33m";
    constexpr const char* RED = "\033[31m";
    constexpr const char* MAGENTA = "\033[35m";
    constexpr const char* WHITE_BOLD = "\033[1;37m";
}

Renderer::Renderer(bool enableColors) : useColors(enableColors) {}

std::string Renderer::colorWrap(const std::string& symbol, const char* ansiCode) const {
    if (!useColors) return symbol;
    return std::string(ansiCode) + symbol + RESET;
}

std::string Renderer::terrainGlyph(const std::string& terrainName) const {
    if (terrainName == "Forest") {
        return colorWrap("^", DARK_GREEN);
    }
    if (terrainName == "Water") {
        return colorWrap("~", LIGHT_BLUE);
    }
    if (terrainName == "Swamp") {
        return colorWrap("*", DARK_BLUE);
    }
    // Pole — отсутствие символа
    return " ";
}

std::string Renderer::neutralGlyph(const NeutralObject& obj) const {
    if (dynamic_cast<const TreasureChest*>(&obj) != nullptr) {
        return colorWrap("C", YELLOW);
    }
    if (dynamic_cast<const Trap*>(&obj) != nullptr) {
        return colorWrap("T", RED);
    }
    if (dynamic_cast<const Altar*>(&obj) != nullptr) {
        return colorWrap("A", MAGENTA);
    }
    if (dynamic_cast<const EnergySource*>(&obj) != nullptr) {
        return colorWrap("E", CYAN);
    }
    return colorWrap("?", YELLOW);
}

std::string Renderer::unitGlyph(const Unit& unit) const {
    const std::string role = unit.getRole();
    char ch = '?';
    if (role.find("Wolf") != std::string::npos) ch = 'W';
    else if (role.find("Bear") != std::string::npos) ch = 'B';
    else if (role.find("Swordsman") != std::string::npos) ch = 'S';
    else if (role.find("Archer") != std::string::npos) ch = 'R';
    else if (role.find("Zombie") != std::string::npos) ch = 'Z';
    else if (role.find("Skeleton") != std::string::npos) ch = 'K';
    else if (!role.empty()) ch = role[0];

    return colorWrap(std::string(1, ch), WHITE_BOLD);
}

void Renderer::render(
    const GameField& field,
    const TerrainMap& terrainMap,
    const std::vector<std::shared_ptr<NeutralObject>>& neutrals,
    const Base* base,
    const std::string& title
) const {
    const int width = field.getWidth();
    const int height = field.getHeight();

    if (!title.empty()) {
        std::cout << "\n=== " << title << " (" << width << "x" << height
            << ", Юнитов: " << field.getCountUnits() << ") ===\n";
    }

    if (width <= 0 || height <= 0) {
        std::cout << "[Поле имеет нулевой размер]\n";
        return;
    }

    for (int x = 0; x < width + 2; ++x) {
        std::cout << "X ";
    }
    std::cout << "\n";

    for (int y = 0; y < height; ++y) {
        std::cout << "X ";
        for (int x = 0; x < width; ++x) {
            std::string cell;

            const Unit* u = field.getUnit(x, y);
            if (u != nullptr) {
                cell = unitGlyph(*u);
            }
            else if (base != nullptr && base->getX() == x && base->getY() == y) {
                cell = colorWrap("B", WHITE_BOLD);
            }
            else {
                const NeutralObject* foundObj = nullptr;
                for (const auto& obj : neutrals) {
                    if (obj && obj->getX() == x && obj->getY() == y) {
                        foundObj = obj.get();
                        break;
                    }
                }

                if (foundObj != nullptr) {
                    cell = neutralGlyph(*foundObj);
                }
                else if (x < terrainMap.getWidth() && y < terrainMap.getHeight()) {
                    TerrainProxy proxy = terrainMap.getTerrainAt(x, y, false);
                    cell = terrainGlyph(proxy.getName());
                }
                else {
                    cell = " ";
                }
            }

            std::cout << cell << " ";
        }
        std::cout << "X\n";
    }

    for (int x = 0; x < width + 2; ++x) {
        std::cout << "X ";
    }
    std::cout << "\n";
}

void Renderer::printLegend() const {
    std::cout << "Легенда: X - граница | (пробел) - Pole | ^ - Forest (тёмно-зелёный) | "
        << "* - Swamp (тёмно-синий) | ~ - Water (голубой) | "
        << "B - Base | C - TreasureChest | T - Trap | A - Altar | E - EnergySource | "
        << "W/B/S/R/Z/K - юниты\n";
}