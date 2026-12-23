#include "GameEngine.h"
#include <stdexcept>
#include <utility>
#include "Base.h"
#include "Unit.h"
#include "TerrainMap.h"
#include "NeutralObject.h"
#include "LoggingProxy.h"

GameEngine::GameEngine(
    std::shared_ptr<Base> base,
    std::shared_ptr<TerrainMap> map,
    std::shared_ptr<LoggingProxy> logger
)
    : base_(std::move(base)), map_(std::move(map)), logger_(std::move(logger)) {
}

void GameEngine::setProgress(const GameProgressData& progress) {
    progress_ = progress;
}

const GameProgressData& GameEngine::getProgress() const {
    return progress_;
}

void GameEngine::setNeutrals(std::vector<std::shared_ptr<NeutralObject>> neutrals) {
    neutrals_ = std::move(neutrals);
}

const std::vector<std::shared_ptr<NeutralObject>>& GameEngine::getNeutrals() const {
    return neutrals_;
}

std::shared_ptr<Base> GameEngine::getBase() const {
    return base_;
}

std::shared_ptr<TerrainMap> GameEngine::getMap() const {
    return map_;
}

GameMemento GameEngine::createMemento() const {
    if (!base_ || !map_) {
        throw std::runtime_error("GameEngine is not initialized");
    }

    BaseData baseData{};
    baseData.hp = base_->getHp();
    baseData.maxHp = base_->getMaxHp();
    baseData.x = base_->getX();
    baseData.y = base_->getY();
    baseData.resources = base_->getResources();

    MapData mapData{};
    mapData.width = map_->getWidth();
    mapData.height = map_->getHeight();
    mapData.tiles = map_->exportTiles();

    std::vector<UnitData> unitsData;
    for (const auto& u : base_->getUnits()) {
        if (!u) continue;
        UnitData ud{};
        ud.id = u->getId();
        ud.role = u->getRole();
        ud.x = u->getX();
        ud.y = u->getY();
        ud.hp = u->getHp();
        ud.atk = u->getAtk();
        ud.armor = u->getUnitArmor();
        unitsData.push_back(ud);
    }

    std::vector<NeutralObjectData> neutralsData;
    for (const auto& n : neutrals_) {
        if (!n) continue;
        NeutralObjectData nd{};
        nd.id = n->getId();
        nd.type = n->getType();
        nd.x = n->getX();
        nd.y = n->getY();
        nd.used = n->isUsed();
        nd.value = n->getStrategy() ? n->getStrategy()->getValue() : 0;
        neutralsData.push_back(nd);
    }

    return GameMemento(progress_, baseData, mapData, std::move(unitsData), std::move(neutralsData));
}

void GameEngine::restore(const GameMemento& memento) {
    if (!base_ || !map_) {
        throw std::runtime_error("GameEngine is not initialized");
    }

    progress_ = memento.getProgress();

    const auto& mapData = memento.getMap();
    map_->importTiles(mapData.width, mapData.height, mapData.tiles);

    const auto& baseData = memento.getBase();
    // Обновляем существующий Base на месте, не ломая указатели у фасада и объектов
    *base_ = Base(baseData.maxHp, baseData.x, baseData.y, logger_);
    int damageToApply = baseData.maxHp - baseData.hp;
    if (damageToApply > 0) {
        base_->takeDamage(damageToApply);
    }
    if (baseData.resources > 0) {
        base_->addResources(baseData.resources);
    }

    for (const auto& ud : memento.getUnits()) {
        auto unit = base_->createUnit(ud.role, ud.id, ud.x, ud.y);
        if (!unit) continue;
        unit->setHp(ud.hp);
        unit->setAtk(ud.atk);
    }

    neutrals_.clear();
    for (const auto& nd : memento.getNeutrals()) {
        std::shared_ptr<NeutralObject> obj;
        if (nd.type == "TreasureChest") {
            obj = std::make_shared<TreasureChest>(nd.x, nd.y, nd.value, base_.get());
        }
        else if (nd.type == "Trap") {
            obj = std::make_shared<Trap>(nd.x, nd.y, nd.value);
        }
        else if (nd.type == "Altar") {
            obj = std::make_shared<Altar>(nd.x, nd.y, nd.value);
        }
        else if (nd.type == "EnergySource") {
            obj = std::make_shared<EnergySource>(nd.x, nd.y, nd.value);
        }
        if (!obj) continue;
        obj->setId(nd.id);
        obj->setUsed(nd.used);
        neutrals_.push_back(obj);
    }

    if (logger_) {
        logger_->log(LogEvent(LogLevel::INFO, "SAVE", "Game state restored from memento"));
    }
}