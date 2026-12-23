#include "GameFacade.h"
#include "Handlers.h"
#include "Base.h"
#include "TerrainMap.h"

GameFacade::GameFacade(GameField& field, Base& base, TerrainMap& terrainMap, int& woodPool)
    : logger_(std::make_shared<LoggingProxy>()),
    mediator_(field, base, terrainMap, woodPool, logger_) {
    base.setLogger(logger_);
    terrainMap.setLogger(logger_);
    initHandlers();
}

std::shared_ptr<LoggingProxy> GameFacade::getLogger() const {
    return logger_;
}

void GameFacade::setEngine(std::shared_ptr<GameEngine> engine) {
    mediator_.setEngine(std::move(engine));
}

void GameFacade::initHandlers() {
    handlers_.clear();
    handlers_.push_back(std::make_unique<CreateHandler>(mediator_));
    handlers_.push_back(std::make_unique<MoveHandler>(mediator_));
    handlers_.push_back(std::make_unique<AttackHandler>(mediator_));
    handlers_.push_back(std::make_unique<CollectHandler>(mediator_));
    handlers_.push_back(std::make_unique<HealHandler>(mediator_));
    handlers_.push_back(std::make_unique<BuildHandler>(mediator_));
    handlers_.push_back(std::make_unique<ResearchHandler>(mediator_));
    handlers_.push_back(std::make_unique<DistributeHandler>(mediator_));
    handlers_.push_back(std::make_unique<ProduceHandler>(mediator_));
    handlers_.push_back(std::make_unique<StatsHandler>(mediator_));
    handlers_.push_back(std::make_unique<SetLoggerHandler>(mediator_));
    handlers_.push_back(std::make_unique<SetFormatHandler>(mediator_));
    handlers_.push_back(std::make_unique<SaveHandler>(mediator_));
    handlers_.push_back(std::make_unique<LoadHandler>(mediator_));
    handlers_.push_back(std::make_unique<HelpHandler>());

    firstHandler_ = handlers_.empty() ? nullptr : handlers_.front().get();
    for (size_t i = 0; i + 1 < handlers_.size(); ++i) {
        handlers_[i]->setNext(handlers_[i + 1].get());
    }
}

std::string GameFacade::processInput(const std::string& input) {
    if (logger_) {
        logger_->log(LogEvent(LogLevel::INFO, "USER", input));
    }
    if (!firstHandler_) {
        return "Ошибка: цепочка обработчиков не инициализирована";
    }
    return firstHandler_->handle(input);
}

std::string GameFacade::createUnit(const std::string& role, int x, int y) {
    return mediator_.createUnit(role, x, y);
}

std::string GameFacade::moveUnit(int unitId, int toX, int toY) {
    return mediator_.moveUnit(unitId, toX, toY);
}

std::string GameFacade::attack(int attackerId, int targetId) {
    return mediator_.attack(attackerId, targetId);
}

std::string GameFacade::collectResource(int unitId, int sourceId) {
    return mediator_.collectResource(unitId, sourceId);
}

std::string GameFacade::heal(int healerId, int targetId) {
    return mediator_.heal(healerId, targetId);
}

std::string GameFacade::buildBuilding(const std::string& buildingType, int x, int y) {
    return mediator_.buildBuilding(buildingType, x, y);
}

std::string GameFacade::research(const std::string& upgradeName) {
    return mediator_.research(upgradeName);
}

std::string GameFacade::distributeResources(const std::string& resourceName, const std::string& targetName, int amount) {
    return mediator_.distributeResources(resourceName, targetName, amount);
}

std::string GameFacade::produceUnit(const std::string& role, int buildingId) {
    return mediator_.produceUnit(role, buildingId);
}

std::string GameFacade::getStats(const std::string& scope) const {
    return mediator_.getStats(scope);
}

std::string GameFacade::saveGame(const std::string& filename) {
    return mediator_.saveCommand(filename);
}

std::string GameFacade::loadGame(const std::string& filename) {
    return mediator_.loadCommand(filename);
}