#include "GameMediator.h"
#include "Base.h"
#include "GameField.h"
#include "IteratorGF.h"
#include "NeutralObject.h"
#include "TerrainMap.h"
#include "TerrainProxy.h"
#include "Unit.h"
#include <algorithm>
#include <cctype>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {
    std::string toLowerCopy(std::string s) {
        for (char& ch : s) {
            ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        }
        return s;
    }

    Unit* findUnitOnField(GameField& field, int unitId, int& outX, int& outY) {
        for (int y = 0; y < field.getHeight(); ++y) {
            for (int x = 0; x < field.getWidth(); ++x) {
                Unit* u = field.getUnit(x, y);
                if (u && u->getId() == unitId) {
                    outX = x;
                    outY = y;
                    return u;
                }
            }
        }
        return nullptr;
    }

    std::string listFieldUnitIds(GameField& field) {
        std::ostringstream oss;
        bool first = true;
        for (int y = 0; y < field.getHeight(); ++y) {
            for (int x = 0; x < field.getWidth(); ++x) {
                Unit* u = field.getUnit(x, y);
                if (u) {
                    if (!first) oss << ", ";
                    oss << u->getId() << "@" << x << "," << y;
                    first = false;
                }
            }
        }
        return first ? "нет" : oss.str();
    }
}

GameMediator::GameMediator(
    std::shared_ptr<GameEngine> engine,
    std::shared_ptr<LoggingProxy> logger
)
    : engine_(std::move(engine)), logger_(std::move(logger)) {
    if (engine_) {
        base_ = engine_->getBase().get();
        terrainMap_ = engine_->getMap().get();
        syncIdCounters();
    }
}

GameMediator::GameMediator(
    GameField& field,
    Base& base,
    TerrainMap& terrainMap,
    int& woodPool,
    std::shared_ptr<LoggingProxy> logger
)
    : field_(&field),
    base_(&base),
    terrainMap_(&terrainMap),
    woodPool_(&woodPool),
    logger_(std::move(logger)) {
    syncIdCounters();
}

void GameMediator::setBalanceConfig(const BalanceConfig& config) {
    balance_ = config;
}

const GameMediator::BalanceConfig& GameMediator::getBalanceConfig() const {
    return balance_;
}

void GameMediator::syncFieldFromBase() {
    if (!field_ || !base_) {
        return;
    }
    field_->clear();
    for (const auto& u : base_->getUnits()) {
        if (u && u->isAlive()) {
            field_->addUnit(u->clone());
        }
    }
}

void GameMediator::syncIdCounters() {
    int maxUnitId = 0;
    if (base_) {
        for (const auto& u : base_->getUnits()) {
            if (u && u->getId() > maxUnitId) {
                maxUnitId = u->getId();
            }
        }
    }
    if (field_) {
        for (int y = 0; y < field_->getHeight(); ++y) {
            for (int x = 0; x < field_->getWidth(); ++x) {
                if (const Unit* u = field_->getUnit(x, y)) {
                    if (u->getId() > maxUnitId) {
                        maxUnitId = u->getId();
                    }
                }
            }
        }
    }
    if (maxUnitId >= nextUnitId_) {
        nextUnitId_ = maxUnitId + 1;
    }

    int maxBuildingId = 0;
    for (const auto& b : buildings_) {
        if (b.id > maxBuildingId) {
            maxBuildingId = b.id;
        }
    }
    if (maxBuildingId >= nextBuildingId_) {
        nextBuildingId_ = maxBuildingId + 1;
    }
}

std::string GameMediator::createUnit(const std::string& role, int x, int y) {
    if (!base_) {
        return "Ошибка: база не инициализирована";
    }
    if (field_ && (x < 0 || y < 0 || x >= field_->getWidth() || y >= field_->getHeight())) {
        return "Ошибка: координаты вне поля";
    }
    if (field_ && field_->getUnit(x, y) != nullptr) {
        return "Ошибка: клетка уже занята";
    }

    const int id = nextUnitId_++;
    auto unit = base_->createUnit(role, id, x, y);
    if (!unit) {
        return "Ошибка создания юнита (неизвестная роль или база разрушена)";
    }

    if (attackUpgraded_) {
        unit->addTempAttackBoost(balance_.attackUpgradeBoost);
    }

    if (field_) {
        if (!field_->addUnit(unit->clone())) {
            return "Ошибка: не удалось разместить юнита на GameField";
        }
    }

    std::ostringstream oss;
    oss << "Создан " << unit->getRole() << " (ID=" << unit->getId() << ") в (" << x << "," << y << ")";
    return oss.str();
}

std::string GameMediator::moveUnit(int unitId, int toX, int toY) {
    if (!field_) {
        return "Ошибка: поле не инициализировано";
    }

    int fromX = -1;
    int fromY = -1;
    Unit* unit = findUnitOnField(*field_, unitId, fromX, fromY);
    if (!unit) {
        return "Ошибка: юнит с ID " + std::to_string(unitId) +
            " не найден (на поле: " + listFieldUnitIds(*field_) + ")";
    }

    if (terrainMap_) {
        TerrainProxy proxy = terrainMap_->getTerrainAt(toX, toY, true);
        if (!proxy.isPassable(unit)) {
            return "Клетка (" + std::to_string(toX) + "," + std::to_string(toY) + ") непроходима";
        }
    }

    if (!field_->moveUnit(fromX, fromY, toX, toY)) {
        return "Не удалось переместить юнита (клетка занята или вне границ)";
    }

    if (base_) {
        for (const auto& u : base_->getUnits()) {
            if (u && u->getId() == unitId) {
                u->move(toX, toY);
                break;
            }
        }
    }

    if (engine_) {
        for (const auto& obj : engine_->getNeutrals()) {
            if (obj && obj->getX() == toX && obj->getY() == toY) {
                Unit* moved = field_->getUnit(toX, toY);
                if (moved) {
                    obj->interact(*moved);
                }
            }
        }
    }

    return "Юнит " + std::to_string(unitId) + " перемещён в (" +
        std::to_string(toX) + "," + std::to_string(toY) + ")";
}

std::string GameMediator::attack(int attackerId, int targetId) {
    if (!field_) {
        return "Ошибка: поле не инициализировано";
    }
    if (attackerId == targetId) {
        return "Ошибка: нельзя атаковать самого себя";
    }

    int ax = -1, ay = -1, tx = -1, ty = -1;
    Unit* attacker = findUnitOnField(*field_, attackerId, ax, ay);
    Unit* target = findUnitOnField(*field_, targetId, tx, ty);
    if (!attacker || !target) {
        return "Ошибка: атакующий или цель не найдены";
    }

    int damage = std::max(1, attacker->getTotalAttack());
    if (terrainMap_) {
        double defBonus = terrainMap_->getTerrainAt(tx, ty, false).getDefenseBonus(target);
        damage = std::max(1, damage - static_cast<int>(defBonus));
    }

    target->takeDamage(damage);

    std::ostringstream oss;
    oss << "Юнит " << attackerId << " нанёс " << damage << " урона юниту " << targetId;
    if (!target->isAlive()) {
        field_->removeUnit(tx, ty);
        oss << " (цель уничтожена)";
    }
    else {
        oss << " (HP цели: " << target->getHp() << ")";
    }
    return oss.str();
}

std::string GameMediator::collectResource(int unitId, int sourceId) {
    if (!field_) {
        return "Ошибка: поле не инициализировано";
    }

    int ux = -1, uy = -1;
    Unit* unit = findUnitOnField(*field_, unitId, ux, uy);
    if (!unit) {
        return "Ошибка: юнит с ID " + std::to_string(unitId) + " не найден";
    }

    if (engine_) {
        for (const auto& obj : engine_->getNeutrals()) {
            if (obj && obj->getId() == sourceId) {
                obj->interact(*unit);
                return "Взаимодействие с объектом ID=" + std::to_string(sourceId) + " выполнено";
            }
        }
    }

    if (woodPool_) {
        *woodPool_ += balance_.defaultResourceGain;
    }
    if (base_) {
        base_->addResources(balance_.defaultResourceGain);
    }
    return "Собрано +" + std::to_string(balance_.defaultResourceGain) + " ресурсов";
}

std::string GameMediator::heal(int healerId, int targetId) {
    if (!field_) {
        return "Ошибка: поле не инициализировано";
    }

    int hx = -1, hy = -1, tx = -1, ty = -1;
    Unit* healer = findUnitOnField(*field_, healerId, hx, hy);
    Unit* target = findUnitOnField(*field_, targetId, tx, ty);
    if (!healer || !target) {
        return "Ошибка: лекарь или цель не найдены";
    }

    target->addHeal(balance_.healAmount);
    return "Юнит " + std::to_string(targetId) + " восстановлен на +" +
        std::to_string(balance_.healAmount) + " HP (текущее: " + std::to_string(target->getHp()) + ")";
}

std::string GameMediator::buildBuilding(const std::string& buildingType, int x, int y) {
    if (field_ && (x < 0 || y < 0 || x >= field_->getWidth() || y >= field_->getHeight())) {
        return "Ошибка: координаты здания вне поля";
    }

    if (woodPool_) {
        if (*woodPool_ < balance_.buildingCost) {
            return "Недостаточно дерева (нужно " + std::to_string(balance_.buildingCost) + ", есть " + std::to_string(*woodPool_) + ")";
        }
        *woodPool_ -= balance_.buildingCost;
    }

    Building b{ nextBuildingId_++, buildingType, "Player", x, y, 1 };
    buildings_.push_back(b);

    if (logger_) {
        logger_->log(LogEvent(
            LogLevel::INFO,
            "BUILD",
            "Built " + buildingType + " (ID=" + std::to_string(b.id) + ") at (" +
            std::to_string(x) + "," + std::to_string(y) + ")"
        ));
    }

    return "Построено здание " + buildingType + " (ID=" + std::to_string(b.id) + ")";
}

std::string GameMediator::research(const std::string& upgradeName) {
    std::string key = toLowerCopy(upgradeName);

    if (woodPool_) {
        if (*woodPool_ < balance_.researchCost) {
            return "Недостаточно дерева для исследования (нужно " + std::to_string(balance_.researchCost) + ")";
        }
        *woodPool_ -= balance_.researchCost;
    }

    if (key == "attack_upgrade" || key == "attack") {
        attackUpgraded_ = true;
        if (field_) {
            for (Unit& u : *field_) {
                u.addTempAttackBoost(balance_.attackUpgradeBoost);
            }
        }
        return "Исследование attack_upgrade завершено (+" + std::to_string(balance_.attackUpgradeBoost) + " к атаке)";
    }

    return "Исследование '" + upgradeName + "' завершено";
}

std::string GameMediator::distributeResources(const std::string& resourceName, const std::string& targetName, int amount) {
    if (amount <= 0) {
        return "Ошибка: количество должно быть положительным";
    }
    if (woodPool_) {
        if (*woodPool_ < amount) {
            return "Недостаточно ресурсов в пуле";
        }
        *woodPool_ -= amount;
    }
    if (base_) {
        base_->addResources(amount);
    }

    for (auto& b : buildings_) {
        if (std::to_string(b.id) == targetName || toLowerCopy(b.type) == toLowerCopy(targetName)) {
            b.level += 1;
            return "Передано " + std::to_string(amount) + " " + resourceName +
                " зданию " + b.type + " (уровень " + std::to_string(b.level) + ")";
        }
    }

    return "Распределено " + std::to_string(amount) + " " + resourceName + " -> " + targetName;
}

std::string GameMediator::produceUnit(const std::string& role, int buildingId) {
    int spawnX = 0;
    int spawnY = 1;
    for (const auto& b : buildings_) {
        if (b.id == buildingId) {
            spawnX = b.x;
            spawnY = b.y;
            break;
        }
    }

    if (field_) {
        for (int radius = 0; radius < std::max(field_->getWidth(), field_->getHeight()); ++radius) {
            for (int dy = -radius; dy <= radius; ++dy) {
                for (int dx = -radius; dx <= radius; ++dx) {
                    int nx = spawnX + dx;
                    int ny = spawnY + dy;
                    if (nx >= 0 && ny >= 0 && nx < field_->getWidth() && ny < field_->getHeight() &&
                        field_->getUnit(nx, ny) == nullptr &&
                        !(base_ && base_->getX() == nx && base_->getY() == ny)) {
                        return createUnit(role, nx, ny);
                    }
                }
            }
        }
    }

    return createUnit(role, spawnX, spawnY);
}

std::string GameMediator::getStats(const std::string& scope) const {
    std::string s = toLowerCopy(scope);
    std::ostringstream oss;

    int unitCount = 0;
    if (field_) {
        for (int y = 0; y < field_->getHeight(); ++y) {
            for (int x = 0; x < field_->getWidth(); ++x) {
                if (field_->getUnit(x, y) != nullptr) {
                    ++unitCount;
                }
            }
        }
    }

    if (s == "units" || s == "all") {
        oss << "Units: " << unitCount;
        if (field_) oss << "/" << field_->getMaxCountUnits();
        oss << "\n";
    }
    if (s == "buildings" || s == "all") {
        oss << "Buildings: " << buildings_.size() << "\n";
    }
    if (s == "resources" || s == "all") {
        oss << "WoodPool: " << (woodPool_ ? *woodPool_ : 0);
        if (base_) oss << ", BaseResources: " << base_->getResources();
        oss << "\n";
    }
    if (s == "all" && base_) {
        oss << "Base HP: " << base_->getHp() << "/" << base_->getMaxHp() << "\n";
    }

    return oss.str();
}

std::string GameMediator::setLoggerMode(const std::string& type, const std::string& filename) {
    if (!logger_) {
        return "Ошибка: логгер не задан";
    }
    logger_->setLoggerFromString(type, filename);
    return "Режим логгера изменён на " + type;
}

std::string GameMediator::setLogFormat(const std::string& formatType) {
    if (!logger_) {
        return "Ошибка: логгер не задан";
    }
    logger_->setFormatterFromString(formatType);
    return "Формат логов изменён на " + formatType;
}

void GameMediator::saveGame(const std::string& path) {
    if (!engine_) {
        throw std::runtime_error("GameEngine is not initialized in GameMediator");
    }
    saver_.save(*engine_, path);
    if (logger_) {
        logger_->log(LogEvent(LogLevel::INFO, "SAVE", "Saved game to " + path));
    }
}

void GameMediator::loadGame(const std::string& path) {
    if (!engine_) {
        throw std::runtime_error("GameEngine is not initialized in GameMediator");
    }
    GameMemento memento = loader_.load(path);
    engine_->restore(memento);
    base_ = engine_->getBase().get();
    terrainMap_ = engine_->getMap().get();

    // Явно восстанавливаем привязку к LoggingProxy без сериализации указателей
    if (logger_) {
        if (base_) {
            base_->setLogger(logger_);
            for (const auto& u : base_->getUnits()) {
                if (u) {
                    u->setLogger(logger_);
                }
            }
        }
        if (terrainMap_) {
            terrainMap_->setLogger(logger_);
        }
        for (const auto& obj : engine_->getNeutrals()) {
            if (obj) {
                obj->setLogger(logger_);
            }
        }
    }

    syncFieldFromBase();
    if (logger_ && field_) {
        for (Unit& u : *field_) {
            u.setLogger(logger_);
        }
    }
    syncIdCounters();
    if (logger_) {
        logger_->log(LogEvent(LogLevel::INFO, "LOAD", "Loaded game from " + path));
    }
}

std::string GameMediator::saveCommand(const std::string& path) {
    try {
        saveGame(path);
        return "Сохранено в " + path;
    }
    catch (const std::exception& ex) {
        return std::string("Ошибка сохранения: ") + ex.what();
    }
}

std::string GameMediator::loadCommand(const std::string& path) {
    try {
        loadGame(path);
        return "Загружено из " + path;
    }
    catch (const std::exception& ex) {
        return std::string("Ошибка загрузки: ") + ex.what();
    }
}

void GameMediator::setEngine(std::shared_ptr<GameEngine> engine) {
    engine_ = std::move(engine);
}

std::shared_ptr<GameEngine> GameMediator::getEngine() const {
    return engine_;
}