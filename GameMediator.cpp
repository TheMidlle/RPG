#include "GameMediator.h"
#include "GameField.h"
#include "IteratorGF.h"
#include "Base.h"
#include "TerrainMap.h"
#include "TerrainProxy.h"
#include "Unit.h"
#include "Factories.h"
#include <algorithm>
#include <cctype>
#include <exception>
#include <sstream>

namespace {
    std::string toLower(std::string s) {
        for (char& ch : s) {
            ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        }
        return s;
    }

    bool inBounds(const GameField& field, int x, int y) {
        return x >= 0 && y >= 0 && x < field.getWidth() && y < field.getHeight();
    }

    bool isCellOccupied(const GameField& field, int x, int y) {
        return field.getUnit(x, y) != nullptr;
    }

    Unit* findUnitById(GameField& field, int id) {
        for (Unit& u : field) {
            if (u.getId() == id) {
                return &u;
            }
        }
        return nullptr;
    }

    std::string factionForRole(const std::string& role) {
        std::string r = toLower(role);
        if (r == "swordsman" || r == "archer") return "human";
        if (r == "zombie" || r == "skeleton") return "undead";
        if (r == "wolf" || r == "bear") return "animal";
        return "";
    }

    std::string factionForBuilding(const std::string& bType) {
        std::string t = toLower(bType);
        if (t == "barracks") return "human";
        if (t == "crypt") return "undead";
        if (t == "den") return "animal";
        return "";
    }
}

GameMediator::GameMediator(GameField& field, Base& base, TerrainMap& terrainMap, int& woodPool,
    std::shared_ptr<LoggingProxy> logger)
    : field_(field), base_(base), terrainMap_(terrainMap), woodPool_(woodPool),
    logger_(std::move(logger)) {
}

std::string GameMediator::createUnit(const std::string& role, int x, int y) {
    std::string r = toLower(role);
    std::string faction = factionForRole(r);
    if (faction.empty()) {
        return "Ошибка: неизвестный тип юнита '" + role + "'";
    }
    if (!inBounds(field_, x, y)) {
        return "Ошибка: координаты (" + std::to_string(x) + "," + std::to_string(y) + ") вне поля";
    }
    if (isCellOccupied(field_, x, y)) {
        return "Ошибка: клетка (" + std::to_string(x) + "," + std::to_string(y) + ") уже занята";
    }

    Unit* created = nullptr;
    if (faction == "human") {
        HumanFactory factory;
        UnitRole uRole = (r == "archer") ? UnitRole::Archer : UnitRole::Swordsman;
        created = base_.createUnit(field_, factory, uRole, x, y);
    }
    else if (faction == "undead") {
        UndeadFactory factory;
        UnitRole uRole = (r == "skeleton") ? UnitRole::Skeleton : UnitRole::Zombie;
        created = base_.createUnit(field_, factory, uRole, x, y);
    }
    else if (faction == "animal") {
        AnimalFactory factory;
        UnitRole uRole = (r == "bear") ? UnitRole::Bear : UnitRole::Wolf;
        created = base_.createUnit(field_, factory, uRole, x, y);
    }

    if (!created) {
        return "Ошибка: не удалось создать юнита '" + r + "'";
    }

    if (attackUpgraded_) {
        created->addTempAttackBoost(2);
    }

    return "Создан юнит " + created->getRole() + " (ID=" + std::to_string(created->getId()) +
        ") в (" + std::to_string(x) + "," + std::to_string(y) + ")";
}

std::string GameMediator::moveUnit(int unitId, int toX, int toY) {
    if (!inBounds(field_, toX, toY)) {
        return "Ошибка: целевая клетка (" + std::to_string(toX) + "," + std::to_string(toY) + ") вне поля";
    }
    if (isCellOccupied(field_, toX, toY)) {
        return "Ошибка: целевая клетка (" + std::to_string(toX) + "," + std::to_string(toY) + ") уже занята";
    }

    Unit* unit = findUnitById(field_, unitId);
    if (!unit) {
        return "Ошибка: юнит с ID=" + std::to_string(unitId) + " не найден";
    }

    int fromX = unit->getX();
    int fromY = unit->getY();

    TerrainProxy proxy = terrainMap_.getTerrainAt(toX, toY, true);
    if (!proxy.isPassable(unit)) {
        return "Отказ: ландшафт в (" + std::to_string(toX) + "," + std::to_string(toY) +
            ") непроходим для юнита ID=" + std::to_string(unitId);
    }

    if (!field_.moveUnit(fromX, fromY, toX, toY)) {
        return "Ошибка: перемещение не выполнено";
    }

    return "Юнит ID=" + std::to_string(unitId) + " перемещён из (" +
        std::to_string(fromX) + "," + std::to_string(fromY) + ") в (" +
        std::to_string(toX) + "," + std::to_string(toY) + ")";
}

std::string GameMediator::attack(int attackerId, int targetId) {
    if (attackerId == targetId) {
        return "Ошибка: нельзя атаковать самого себя";
    }

    Unit* attacker = findUnitById(field_, attackerId);
    Unit* target = findUnitById(field_, targetId);
    if (!attacker || !target) {
        return "Ошибка: атакующий или цель не найдены";
    }

    int dmg = attacker->getTotalAttack();
    int beforeHp = target->getUnitHealth();
    target->takeDamage(dmg);
    int afterHp = target->getUnitHealth();
    int dealt = std::max(0, beforeHp - afterHp);

    if (logger_) {
        std::ostringstream cmsg;
        cmsg << attacker->getRole() << " (ID=" << attackerId << ") deals " << dealt
            << " damage to " << target->getRole() << " (ID=" << targetId
            << "), target HP: " << afterHp;
        logger_->log(LogEvent(
            afterHp == 0 ? LogLevel::ALERT : LogLevel::INFO,
            "COMBAT",
            cmsg.str()
        ));
    }

    std::ostringstream out;
    out << "Юнит ID=" << attackerId << " атаковал ID=" << targetId
        << " (урон: " << dealt << ", осталось HP: " << afterHp << ")";

    if (afterHp == 0) {
        int tx = target->getX();
        int ty = target->getY();
        field_.removeUnit(tx, ty);
        out << " [цель уничтожена]";
    }

    return out.str();
}

std::string GameMediator::collectResource(int unitId, int sourceId) {
    Unit* unit = findUnitById(field_, unitId);
    if (!unit) {
        return "Ошибка: юнит с ID=" + std::to_string(unitId) + " не найден";
    }

    int gained = 20;
    woodPool_ += gained;

    if (logger_) {
        logger_->log(LogEvent(
            LogLevel::INFO,
            "UNIT:" + unit->getRole(),
            unit->getRole() + " (ID=" + std::to_string(unitId) + ") gathered +" +
            std::to_string(gained) + " wood from source #" + std::to_string(sourceId)
        ));
    }

    return "Юнит ID=" + std::to_string(unitId) + " собрал +" + std::to_string(gained) +
        " дерева (источник #" + std::to_string(sourceId) + ", всего дерева: " +
        std::to_string(woodPool_) + ")";
}

std::string GameMediator::heal(int healerId, int targetId) {
    Unit* healer = findUnitById(field_, healerId);
    Unit* target = findUnitById(field_, targetId);
    if (!healer || !target) {
        return "Ошибка: лекарь или цель не найдены";
    }

    int beforeHp = target->getUnitHealth();
    target->addHeal(15);
    int afterHp = target->getUnitHealth();

    return "Юнит ID=" + std::to_string(healerId) + " вылечил ID=" + std::to_string(targetId) +
        " (HP: " + std::to_string(beforeHp) + " -> " + std::to_string(afterHp) + ")";
}

std::string GameMediator::buildBuilding(const std::string& buildingType, int x, int y) {
    std::string t = toLower(buildingType);
    std::string faction = factionForBuilding(t);
    if (faction.empty()) {
        return "Ошибка: неизвестный тип постройки '" + buildingType + "' (доступны: barracks, crypt, den)";
    }
    if (!inBounds(field_, x, y)) {
        return "Ошибка: координаты (" + std::to_string(x) + "," + std::to_string(y) + ") вне поля";
    }

    const int cost = 40;
    if (woodPool_ < cost) {
        return "Ошибка: недостаточно дерева для " + t + " (нужно " +
            std::to_string(cost) + ", есть " + std::to_string(woodPool_) + ")";
    }

    woodPool_ -= cost;
    Building b;
    b.id = nextBuildingId_++;
    b.type = t;
    b.faction = faction;
    b.x = x;
    b.y = y;
    b.level = 1;
    buildings_.push_back(b);

    if (logger_) {
        logger_->log(LogEvent(
            LogLevel::INFO,
            "BASE",
            "Built " + t + " (ID=" + std::to_string(b.id) + ") at (" +
            std::to_string(x) + "," + std::to_string(y) + ")"
        ));
    }

    return "Построено здание " + t + " (ID=" + std::to_string(b.id) +
        ") в (" + std::to_string(x) + "," + std::to_string(y) +
        "), остаток дерева: " + std::to_string(woodPool_);
}

std::string GameMediator::research(const std::string& upgradeName) {
    std::string u = toLower(upgradeName);
    if (u != "attack_upgrade") {
        return "Ошибка: неизвестное улучшение '" + upgradeName + "' (доступно: attack_upgrade)";
    }
    if (attackUpgraded_) {
        return "Улучшение attack_upgrade уже изучено";
    }

    const int cost = 30;
    if (woodPool_ < cost) {
        return "Ошибка: недостаточно дерева для attack_upgrade (нужно " +
            std::to_string(cost) + ", есть " + std::to_string(woodPool_) + ")";
    }

    woodPool_ -= cost;
    attackUpgraded_ = true;

    for (Unit& unit : field_) {
        unit.addTempAttackBoost(2);
    }

    if (logger_) {
        logger_->log(LogEvent(
            LogLevel::INFO,
            "BASE",
            "Research '" + u + "' completed (+2 attack)"
        ));
    }

    return "Исследовано attack_upgrade (+2 к атаке), остаток дерева: " + std::to_string(woodPool_);
}

std::string GameMediator::distributeResources(const std::string& resourceName, const std::string& targetName, int amount) {
    if (amount <= 0) {
        return "Ошибка: количество должно быть больше 0";
    }
    if (toLower(resourceName) != "wood") {
        return "Ошибка: поддерживается ресурс 'wood'";
    }
    if (woodPool_ < amount) {
        return "Ошибка: недостаточно дерева (есть " + std::to_string(woodPool_) +
            ", нужно " + std::to_string(amount) + ")";
    }

    bool isNum = !targetName.empty() &&
        std::all_of(targetName.begin(), targetName.end(), ::isdigit);
    if (isNum) {
        int id = std::stoi(targetName);
        for (Building& b : buildings_) {
            if (b.id == id) {
                woodPool_ -= amount;
                b.level += 1;
                return "Передано " + std::to_string(amount) + " дерева зданию #" +
                    std::to_string(b.id) + " (" + b.type + "), уровень: " +
                    std::to_string(b.level) + ", остаток дерева: " + std::to_string(woodPool_);
            }
        }
        return "Ошибка: постройка с ID=" + std::to_string(id) + " не найдена";
    }

    std::string targetType = toLower(targetName);
    for (Building& b : buildings_) {
        if (b.type == targetType) {
            woodPool_ -= amount;
            b.level += 1;
            return "Передано " + std::to_string(amount) + " дерева в " + b.type +
                " (ID=" + std::to_string(b.id) + "), уровень: " + std::to_string(b.level) +
                ", остаток дерева: " + std::to_string(woodPool_);
        }
    }

    return "Ошибка: постройка '" + targetName + "' не найдена";
}

std::string GameMediator::produceUnit(const std::string& role, int buildingId) {
    std::string r = toLower(role);
    std::string uFaction = factionForRole(r);
    if (uFaction.empty()) {
        return "Ошибка: неизвестный тип юнита '" + role + "'";
    }

    const Building* bld = nullptr;
    for (const Building& b : buildings_) {
        if (b.id == buildingId) {
            bld = &b;
            break;
        }
    }
    if (!bld) {
        return "Ошибка: постройка с ID=" + std::to_string(buildingId) + " не найдена";
    }
    if (bld->faction != uFaction) {
        return "Ошибка: постройка '" + bld->type + "' не подходит для ветки '" + uFaction + "'";
    }

    const int cost = 25;
    if (woodPool_ < cost) {
        return "Ошибка: недостаточно дерева для производства (нужно " +
            std::to_string(cost) + ", есть " + std::to_string(woodPool_) + ")";
    }

    const int dx[5] = { 0, 1, -1, 0, 0 };
    const int dy[5] = { 0, 0, 0, 1, -1 };
    int spawnX = -1;
    int spawnY = -1;
    for (int i = 0; i < 5; ++i) {
        int nx = bld->x + dx[i];
        int ny = bld->y + dy[i];
        if (inBounds(field_, nx, ny) && !isCellOccupied(field_, nx, ny)) {
            spawnX = nx;
            spawnY = ny;
            break;
        }
    }
    if (spawnX == -1) {
        return "Ошибка: нет свободной клетки рядом с постройкой ID=" + std::to_string(buildingId);
    }

    woodPool_ -= cost;
    return createUnit(r, spawnX, spawnY);
}

std::string GameMediator::getStats(const std::string& scope) const {
    std::string s = toLower(scope);
    std::ostringstream out;

    if (s == "all" || s == "resources") {
        out << "[Ресурсы] Дерево: " << woodPool_
            << ", Улучшение атаки: " << (attackUpgraded_ ? "да" : "нет") << "\n";
    }
    if (s == "all" || s == "buildings") {
        out << "[Постройки] Всего: " << buildings_.size() << "\n";
        for (const Building& b : buildings_) {
            out << "  - #" << b.id << " " << b.type << " (" << b.faction << ") в ("
                << b.x << "," << b.y << "), ур." << b.level << "\n";
        }
    }
    if (s == "all" || s == "units") {
        out << "[Юниты] Всего: " << field_.getCountUnits() << "\n";
        for (int y = 0; y < field_.getHeight(); ++y) {
            for (int x = 0; x < field_.getWidth(); ++x) {
                const Unit* u = field_.getUnit(x, y);
                if (u) {
                    out << "  - " << *u << "\n";
                }
            }
        }
    }
    return out.str();
}

std::string GameMediator::setLoggerMode(const std::string& type, const std::string& filename) {
    if (!logger_) {
        return "Ошибка: логгер не инициализирован";
    }
    try {
        logger_->setLoggerFromString(type, filename);
        return "Режим логгера изменён на: " + type +
            (toLower(type) == "file" ? " (" + filename + ")" : "");
    }
    catch (const std::exception& ex) {
        return std::string("Ошибка смены логгера: ") + ex.what();
    }
}

std::string GameMediator::setLogFormat(const std::string& formatType) {
    if (!logger_) {
        return "Ошибка: логгер не инициализирован";
    }
    try {
        logger_->setFormatterFromString(formatType);
        return "Формат логов изменён на: " + formatType;
    }
    catch (const std::exception& ex) {
        return std::string("Ошибка смены формата: ") + ex.what();
    }
}