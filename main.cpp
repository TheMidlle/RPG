#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

#include "Base.h"
#include "Factories.h"
#include "Formatters.h"
#include "GameEngine.h"
#include "GameFacade.h"
#include "GameField.h"
#include "GameMediator.h"
#include "Loggers.h"
#include "LoggingProxy.h"
#include "NeutralObject.h"
#include "Renderer.h"
#include "Terrain.h"
#include "TerrainMap.h"

namespace {
    void corruptByteInFile(const std::string& path) {
        std::fstream file(path, std::ios::in | std::ios::out | std::ios::binary);
        if (!file.is_open()) return;
        file.seekg(0, std::ios::end);
        auto size = file.tellg();
        if (size <= 0) return;
        auto pos = size - static_cast<std::streamoff>(1);
        file.seekg(pos);
        char ch = 0;
        file.get(ch);
        ch ^= 0x01;
        file.seekp(pos);
        file.put(ch);
    }

    std::string trim(const std::string& s) {
        size_t start = 0;
        while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) ++start;
        size_t end = s.size();
        while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) --end;
        return s.substr(start, end - start);
    }

    std::string toLower(std::string s) {
        for (char& ch : s) {
            ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        }
        return s;
    }

    void syncFieldFromBase(GameField& field, const Base& base) {
        field.clear();
        for (const auto& u : base.getUnits()) {
            if (u && u->isAlive()) {
                field.addUnit(u->clone());
            }
        }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    auto map = std::make_shared<TerrainMap>(5, 5);
    map->setTerrain(2, 1, std::make_unique<Forest>());
    map->setTerrain(3, 2, std::make_unique<Water>());
    map->setTerrain(1, 3, std::make_unique<Swamp>());

    GameField field(5, 5, 20);
    int woodPool = 100;

    auto base = std::make_shared<Base>(100, 0, 0);
    GameFacade facade(field, *base, *map, woodPool);
    auto logger = facade.getLogger();

    base->setLogger(logger);
    map->setLogger(logger);

    auto initialUnit = base->createUnit("knight", 1, 1, 1);
    if (initialUnit) {
        field.addUnit(initialUnit->clone());
    }

    std::vector<std::shared_ptr<NeutralObject>> neutrals;
    neutrals.push_back(std::make_shared<TreasureChest>(4, 1, 25, base.get()));
    neutrals.push_back(std::make_shared<Trap>(2, 3, 12));
    neutrals.push_back(std::make_shared<Altar>(3, 4));
    neutrals.push_back(std::make_shared<EnergySource>(1, 4, 20));

    auto engine = std::make_shared<GameEngine>(base, map, logger);
    engine->setProgress({ 1, 50, 200 });
    engine->setNeutrals(neutrals);
    facade.setEngine(engine);

    GameMediator saveMediator(engine, logger);
    Renderer renderer(true);

    const std::string savePath = "test_save.sav";
    saveMediator.saveGame(savePath);

    engine->setProgress({ 2, 10, 50 });
    saveMediator.loadGame(savePath);
    syncFieldFromBase(field, *base);
    std::cout << "Restored turn: " << engine->getProgress().turn << "\n";

    corruptByteInFile(savePath);
    const int turnBeforeCorrupt = engine->getProgress().turn;
    const int baseHpBeforeCorrupt = engine->getBase()->getHp();
    try {
        saveMediator.loadGame(savePath);
    }
    catch (const std::exception& ex) {
        std::cout << "Expected error on corrupted save: " << ex.what() << "\n";
    }
    std::cout << "State preserved after failed load: turn "
        << turnBeforeCorrupt << " -> " << engine->getProgress().turn
        << ", base HP " << baseHpBeforeCorrupt << " -> " << engine->getBase()->getHp() << "\n";

    renderer.render(field, *map, engine->getNeutrals(), base.get(), "Состояние после теста");
    renderer.printLegend();
    std::cout << "Введите команду (help, map, save [путь], load [путь], exit):\n";

    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;

        std::string clean = trim(line);
        if (clean.empty()) continue;

        std::string lower = toLower(clean);
        if (lower == "exit" || lower == "quit") break;

        if (lower == "map" || lower == "render") {
            renderer.render(field, *map, engine->getNeutrals(), base.get(), "Текущее поле");
            continue;
        }

        std::string result = facade.processInput(clean);
        std::cout << result << "\n";
        renderer.render(field, *map, engine->getNeutrals(), base.get(), "После команды");
    }

    return 0;
}