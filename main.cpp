#include <iostream>
#include <memory>
#include "GameField.h"
#include "Factories.h"
#include <windows.h>

void printUnitsOnField(GameField& field, const std::string& fieldName) {
    std::cout << "--- Содержимое поля  << fieldName << \n";
    if (field.isClear()) {
        std::cout << "[Поле пустое]\n";
        return;
    }

    for (Unit& unit : field) {
        std::cout << "  - Юнит: " << unit.getRole()
            << " | Здоровье: " << unit.getUnitHealth()
            << " | Координаты: (" << unit.getX() << ", " << unit.getY() << ")\n";
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    AnimalFactory animalFactory;
    HumanFactory humanFactory;

    std::cout << "========================================\n";
    std::cout << "СЦЕНАРИЙ 1\n";
    std::cout << "========================================\n";

    GameField field1(10, 10, 15);
 
    field1.spawnUnit(animalFactory, UnitRole::Wolf, 1, 1);
    field1.spawnUnit(humanFactory, UnitRole::Swordsman, 5, 5);
    field1.spawnUnit(animalFactory, UnitRole::Wolf, 8, 9);

    printUnitsOnField(field1, "Field 1");

    std::cout << "\n> Наносим всем по 20 урона через range-based for:\n";
    for (Unit& unit : field1) {
        unit.takeDamage(20);
    }
    printUnitsOnField(field1, "Field 1 (после урона)");


    std::cout << "\n========================================\n";
    std::cout << "СЦЕНАРИЙ 2:\n";
    std::cout << "========================================\n";


    GameField fieldCopy = field1;

    std::cout << "> Меняем здоровье юниту в fieldCopy...\n";
    Unit* unitInCopy = fieldCopy.getUnit(1, 1);
    if (unitInCopy) {
        unitInCopy->takeDamage(50);
    }

    std::cout << "Оригинал (Unit на 1,1): "
        << field1.getUnit(1, 1)->getUnitHealth() << " HP (не изменился)\n";
    std::cout << "Копия   (Unit на 1,1): "
        << fieldCopy.getUnit(1, 1)->getUnitHealth() << " HP (получил урон)\n";


    std::cout << "\n========================================\n";
    std::cout << "СЦЕНАРИЙ 3:\n";
    std::cout << "========================================\n";

    GameField movedField = std::move(field1);

    std::cout << "Старое поле field1 после std::move:\n";
    printUnitsOnField(field1, "field1 (донор)");

    std::cout << "\nНовое поле movedField (забрало всех юнитов себе):\n";
    printUnitsOnField(movedField, "movedField (получатель)");

    return 0;
}