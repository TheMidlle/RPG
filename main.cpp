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
#include "NeutralObject.h"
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
    }

    void runLoggedCommand(GameFacade& facade, const std::string& cmd) {
        std::cout << "\n> [ВВОД] " << cmd << "\n";
        std::string res = facade.processInput(cmd);
        std::cout << "[ВЫВОД] " << res << "\n";
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    constexpr int MAP_W = 16;
    constexpr int MAP_H = 10;

    Base base(1, 1, 100, 10, 5, 100, ResourceType::Gold, 10);
    GameField field(MAP_W, MAP_H, 16);
    TerrainMap terrainMap(MAP_W, MAP_H);
    generateMapLayout(terrainMap);

    int woodPool = 200;
    GameFacade facade(field, base, terrainMap, woodPool);

    std::cout << "=== СЦЕНАРИЙ 1: Логирование в консоль в текстовом формате ===\n";
    runLoggedCommand(facade, "set_logger console");
    runLoggedCommand(facade, "set_format text");
    runLoggedCommand(facade, "create unit swordsman at 2,2");
    runLoggedCommand(facade, "create unit wolf at 3,3");
    runLoggedCommand(facade, "move unit 1 to 3,2");
    runLoggedCommand(facade, "attack unit 1 target 2");

    std::cout << "\n=== СЦЕНАРИЙ 2: Логирование в файл в формате JSON ===\n";
    runLoggedCommand(facade, "set_logger file game_log.json");
    runLoggedCommand(facade, "set_format json");
    runLoggedCommand(facade, "build barracks at 5,5");
    runLoggedCommand(facade, "research attack_upgrade");

    std::cout << "\n=== СЦЕНАРИЙ 3: Отключение (null) и повторное включение логирования ===\n";
    runLoggedCommand(facade, "set_logger null");
    runLoggedCommand(facade, "create unit archer at 4,2");
    runLoggedCommand(facade, "set_logger console");
    runLoggedCommand(facade, "stats");

    std::cout << "\n=== СЦЕНАРИЙ 4: Переключение форматов на лету (CSV <-> TEXT) и события ENV ===\n";
    runLoggedCommand(facade, "set_format csv");
    runLoggedCommand(facade, "collect unit 1 from 1");
    terrainMap.setTerrain(7, 7, std::make_unique<Swamp>());

    TreasureChest chest(3, 2, 30, &base);
    chest.setLogger(facade.getLogger());
    Unit* u1 = field.getUnit(3, 2);
    if (u1) {
        chest.interact(*u1);
    }

    runLoggedCommand(facade, "set_format text");
    runLoggedCommand(facade, "collect unit 1 from 2");

    std::cout << "\n=== ПРОВЕРКА operator<<, parse И НЕЗАВИСИМОСТИ КОПИИ ===\n";
    std::cout << base << "\n";
    std::cout << chest << "\n";
    if (u1) {
        std::cout << *u1 << "\n";
    }

    Base parsedBase = Base::parse("Base 2 3 150 12 8 300");
    std::cout << "Parsed: " << parsedBase << "\n";

    GameField fieldCopy = field;
    if (Unit* copyUnit = fieldCopy.getUnit(3, 2)) {
        copyUnit->move(6, 6);
        std::cout << "Оригинал на (3,2): " << (field.getUnit(3, 2) ? "есть" : "нет")
            << ", копия на (3,2): " << (fieldCopy.getUnit(3, 2) ? "есть" : "нет") << "\n";
    }

    std::cout << "\n=== ИНТЕРАКТИВНЫЙ РЕЖИМ (введите 'help' или 'exit') ===\n";
    std::string line;
    while (std::cout << "\n> " && std::getline(std::cin, line)) {
        if (line == "exit" || line == "quit") {
            break;
        }
        if (line.empty()) {
            continue;
        }
        std::cout << facade.processInput(line) << "\n";
    }

    return 0;
}