#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <windows.h>

#include "GameField.h"
#include "IteratorGF.h"
#include "Factories.h"
#include "Base.h"
#include "Terrain.h"
#include "TerrainMap.h"
#include "GameFacade.h"

namespace {
    void generateMapLayout(TerrainMap& map) {
        const int w = map.getWidth();
        const int h = map.getHeight();

        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                map.setTerrain(x, y, std::make_unique<Pole>());
            }
        }

        for (int y = 2; y <= 5; ++y) {
            for (int x = 3; x <= 8; ++x) {
                map.setTerrain(x, y, std::make_unique<Forest>());
            }
        }

        map.setTerrain(5, 3, std::make_unique<Pole>());
        map.setTerrain(5, 4, std::make_unique<Pole>());

        for (int y = 0; y < h; ++y) {
            int riverX = 12;
            if (y >= 3 && y <= 6) riverX = 13;
            else if (y >= 7 && y <= 10) riverX = 12;
            else if (y > 10) riverX = 11;

            if (riverX >= 0 && riverX < w) {
                map.setTerrain(riverX, y, std::make_unique<Water>());
            }
        }
        map.setTerrain(13, 6, std::make_unique<Pole>());

        for (int y = 4; y <= 9; ++y) {
            for (int x = 16; x <= 20; ++x) {
                if ((x + y) % 4 != 0) {
                    map.setTerrain(x, y, std::make_unique<Swamp>());
                }
            }
        }
        map.setTerrain(18, 6, std::make_unique<Pole>());
        map.setTerrain(18, 7, std::make_unique<Pole>());
    }

    void runLoggedCommand(GameFacade& facade, const std::string& cmd) {
        std::cout << "\n> [ВВОД] " << cmd << "\n";
        std::string res = facade.processInput(cmd);
        std::cout << "[ВЫВОД]\n" << res << "\n";
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    constexpr int MAP_W = 24;
    constexpr int MAP_H = 14;

    Base base(1, 1, 100, 10, 5, 100, ResourceType::Gold, 10);
    GameField field(MAP_W, MAP_H, 16);
    TerrainMap terrainMap(MAP_W, MAP_H);
    generateMapLayout(terrainMap);

    int woodPool = 150;
    GameFacade facade(field, base, terrainMap, woodPool);

    std::cout << "=== СЦЕНАРИЙ 1: Создание юнитов и статистика ===\n";
    runLoggedCommand(facade, "create unit swordsman at 2,2");
    runLoggedCommand(facade, "create unit wolf at 2,6");
    runLoggedCommand(facade, "create unit zombie at 2,8");
    runLoggedCommand(facade, "stats");

    std::cout << "\n=== СЦЕНАРИЙ 2: Перемещение и атака ===\n";
    runLoggedCommand(facade, "move unit 1 to 3,3");
    runLoggedCommand(facade, "move unit 2 to 3,4");
    runLoggedCommand(facade, "attack unit 1 target 2");
    runLoggedCommand(facade, "stats units");

    std::cout << "\n=== СЦЕНАРИЙ 3: Постройка, исследование и производство ===\n";
    runLoggedCommand(facade, "build barracks at 4,4");
    runLoggedCommand(facade, "research attack_upgrade");
    runLoggedCommand(facade, "produce archer in 1");
    runLoggedCommand(facade, "stats buildings");

    std::cout << "\n=== СЦЕНАРИЙ 4: Сбор и распределение ресурсов ===\n";
    runLoggedCommand(facade, "collect unit 1 from 1");
    runLoggedCommand(facade, "distribute wood to barracks 50");
    runLoggedCommand(facade, "stats resources");

    std::cout << "\n=== ПРОВЕРКА ОШИБОК ===\n";
    runLoggedCommand(facade, "unknown command 123");
    runLoggedCommand(facade, "move unit abc to 1,1");
    runLoggedCommand(facade, "create unit swordsman at 3,3");
    runLoggedCommand(facade, "distribute wood to barracks 99999");

    std::cout << "\n=== ИНТЕРАКТИВНЫЙ РЕЖИМ (введите 'help' или 'exit') ===\n";
    std::string line;
    while (std::cout << "\n> " && std::getline(std::cin, line)) {
        if (line == "exit" || line == "quit") {
            break;
        }
        if (line.empty()) {
            continue;
        }
        std::string output = facade.processInput(line);
        std::cout << output << "\n";
    }

    return 0;
}