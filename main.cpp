#include <iostream>
#include <memory>
#include <string>
#include <windows.h>

#include "GameField.h"
#include "IteratorGF.h"
#include "Factories.h"
#include "Base.h"
#include "TerrainMap.h"
#include "NeutralObject.h"
#include "GameController.h"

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
}

void printUnitsOnField(GameField& field, const std::string& fieldName) {
    std::cout << "--- Содержимое поля: " << fieldName << " (Всего юнитов: " << field.getCountUnits() << ") ---\n";
    if (field.isClear()) {
        std::cout << "[Поле пустое]\n";
        return;
    }

    for (const Unit& unit : field) {
        std::cout << "  - Юнит: " << unit.getRole()
            << " | HP: " << unit.getUnitHealth()
            << " | Бонус атаки: +" << unit.getTempAttackBoost()
            << " | Координаты: (" << unit.getX() << ", " << unit.getY() << ")\n";
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    if (hOut != INVALID_HANDLE_VALUE && GetConsoleMode(hOut, &dwMode)) {
        SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }

    constexpr int MAP_W = 24;
    constexpr int MAP_H = 14;

    AnimalFactory animalFactory;
    HumanFactory humanFactory;
    UndeadFactory undeadFactory;

    Base humanBase(1, 1, 100, 5, 5, 25, ResourceType::Gold, 10);
    GameField field(MAP_W, MAP_H, 16);
    TerrainMap terrainMap(MAP_W, MAP_H);

    generateMapLayout(terrainMap);

    GameController controller(humanBase, field, terrainMap);

    auto chest1 = std::make_shared<TreasureChest>(6, 6, 20, &humanBase);
    auto chest2 = std::make_shared<TreasureChest>(18, 6, 15, &humanBase);
    auto trap1 = std::make_shared<Trap>(7, 4, 1);
    auto trap2 = std::make_shared<Trap>(17, 5, 1);
    auto altar1 = std::make_shared<Altar>(10, 6);
    auto source1 = std::make_shared<EnergySource>(15, 6, 10);

    controller.addNeutralObject(chest1);
    controller.addNeutralObject(chest2);
    controller.addNeutralObject(trap1);
    controller.addNeutralObject(trap2);
    controller.addNeutralObject(altar1);
    controller.addNeutralObject(source1);

    std::cout << "\n========================================\n";
    std::cout << "СЦЕНАРИЙ 1: Генерация карты, база и спавн юнитов\n";
    std::cout << "========================================\n";
    Unit* swordsman = controller.spawnUnitAt(humanFactory, UnitRole::Swordsman, 2, 2);
    Unit* wolf = controller.spawnUnitAt(animalFactory, UnitRole::Wolf, 2, 6);
    Unit* zombie = controller.spawnUnitAt(undeadFactory, UnitRole::Zombie, 2, 8);
    controller.spawnUnitAt(humanFactory, UnitRole::Archer, 2, 10);

    controller.renderMap("Стартовая карта (24x14)", true);
    printUnitsOnField(field, "После Сценария 1");

    std::cout << "\n========================================\n";
    std::cout << "СЦЕНАРИЙ 2: Перемещение по лесу, реке, болотам и полю\n";
    std::cout << "========================================\n";
    if (wolf) {
        controller.moveUnitWithTerrainCheck(2, 6, 3, 5);
        controller.moveUnitWithTerrainCheck(3, 5, 10, 5, false);
        controller.moveUnitWithTerrainCheck(10, 5, 12, 5);
    }

    if (swordsman) {
        controller.moveUnitWithTerrainCheck(2, 2, 4, 3);
        controller.moveUnitWithTerrainCheck(4, 3, 10, 6, false);
        controller.moveUnitWithTerrainCheck(10, 6, 13, 6);
        controller.moveUnitWithTerrainCheck(13, 6, 15, 6);
    }
    if (zombie) {
        controller.moveUnitWithTerrainCheck(2, 8, 8, 8, false);
        controller.moveUnitWithTerrainCheck(8, 8, 16, 8);
    }

    controller.renderMap("После перемещений по ландшафту");

    std::cout << "\n========================================\n";
    std::cout << "СЦЕНАРИЙ 3: Нейтральные объекты и операторы\n";
    std::cout << "========================================\n";
    if (swordsman) {
        *swordsman / *source1;

        controller.moveUnitWithTerrainCheck(15, 6, 13, 6, false);
        controller.moveUnitWithTerrainCheck(13, 6, 10, 6, false);
        *swordsman** altar1;

        controller.moveUnitWithTerrainCheck(10, 6, 6, 6, false);
        *swordsman + *chest1;

        controller.spawnUnitAt(humanFactory, UnitRole::Archer, 2, 10);
    }

    if (wolf) {
        controller.moveUnitWithTerrainCheck(10, 5, 7, 4, false);
        *wolf - *trap1;
    }

    std::cout << "\n========================================\n";
    std::cout << "СЦЕНАРИЙ 4: Уничтожение юнита и Observer\n";
    std::cout << "========================================\n";
    if (wolf) {
        std::cout << "Активных юнитов на базе до уничтожения: " << humanBase.getActiveUnitsCount() << "\n";
        wolf->takeDamage(100);
        field.removeUnit(wolf->getX(), wolf->getY());
        std::cout << "Активных юнитов на базе после уничтожения: " << humanBase.getActiveUnitsCount() << "\n";
    }

    std::cout << "\n========================================\n";
    std::cout << "ПРОВЕРКА ССЫЛОК / ВЛАДЕНИЯ\n";
    std::cout << "========================================\n";
    if (swordsman) {
        Unit* aliasPtr = swordsman;
        aliasPtr->addTempAttackBoost(3);
        std::cout << "Бонус атаки через исходный указатель: +" << swordsman->getTempAttackBoost()
            << ", через aliasPtr: +" << aliasPtr->getTempAttackBoost() << "\n";
    }

    controller.renderMap("Итоговое состояние карты (24x14)", true);
    printUnitsOnField(field, "Итоговый список юнитов");

    return 0;
}