#include "Base.h"
#include "GameField.h"
#include "Unit.h"
#include "Units_Role.h"
#include <algorithm>
#include <sstream>

Base::Base(int hp, int x, int y, std::shared_ptr<LoggingProxy> logger)
    : hp_(hp), maxHp_(hp), x_(x), y_(y), logger_(std::move(logger)) {
}

Base::~Base() = default;

void Base::setLogger(std::shared_ptr<LoggingProxy> logger) {
    logger_ = std::move(logger);
    for (auto& u : units_) {
        if (u) {
            u->setLogger(logger_);
        }
    }
}

int Base::getHp() const { return hp_; }
int Base::getMaxHp() const { return maxHp_; }
int Base::getX() const { return x_; }
int Base::getY() const { return y_; }
bool Base::isDestroyed() const { return hp_ <= 0; }

ResourceType Base::getResourceType() const { return resourceType_; }
int Base::getResources() const { return resources_; }

void Base::addResources(int amount) {
    if (amount <= 0) return;
    resources_ += amount;
    logEvent(LogLevel::INFO, "Added " + std::to_string(amount) + " " + resourceTypeName(resourceType_) +
        " (total: " + std::to_string(resources_) + ")");
}

bool Base::spendResources(int amount) {
    if (amount <= 0) return true;
    if (resources_ < amount) {
        logEvent(LogLevel::WARNING, "Not enough " + resourceTypeName(resourceType_) +
            " (need " + std::to_string(amount) + ", have " + std::to_string(resources_) + ")");
        return false;
    }
    resources_ -= amount;
    logEvent(LogLevel::INFO, "Spent " + std::to_string(amount) + " " + resourceTypeName(resourceType_) +
        " (left: " + std::to_string(resources_) + ")");
    return true;
}

void Base::logEvent(LogLevel level, const std::string& message) {
    if (!logger_) {
        return;
    }
    logger_->log(LogEvent(level, "BASE", message));
}

void Base::takeDamage(int amount) {
    if (amount <= 0 || isDestroyed()) {
        return;
    }

    hp_ = std::max(0, hp_ - amount);

    std::ostringstream oss;
    oss << "Took " << amount << " damage; state: hp=" << hp_ << "/" << maxHp_
        << ", pos=(" << x_ << "," << y_ << ")";

    if (hp_ == 0) {
        oss << " [DESTROYED]";
        logEvent(LogLevel::ALERT, oss.str());
    }
    else {
        logEvent(LogLevel::WARNING, oss.str());
    }
}

void Base::heal(int amount) {
    if (amount <= 0 || isDestroyed()) {
        return;
    }
    hp_ = std::min(maxHp_, hp_ + amount);
    logEvent(LogLevel::INFO, "Healed " + std::to_string(amount) + " hp (" +
        std::to_string(hp_) + "/" + std::to_string(maxHp_) + ")");
}

std::shared_ptr<Unit> Base::createUnit(const std::string& role, int id, int x, int y) {
    if (isDestroyed()) {
        logEvent(LogLevel::ERROR, "Cannot create unit: base is destroyed");
        return nullptr;
    }

    HumanFactory humanFactory;
    UndeadFactory undeadFactory;
    AnimalFactory animalFactory;

    std::unique_ptr<Unit> unit;
    if (role == "Swordsman" || role == "knight" || role == "swordsman") {
        unit = humanFactory.createUnit(UnitRole::Swordsman, x, y);
    }
    else if (role == "Archer" || role == "archer") {
        unit = humanFactory.createUnit(UnitRole::Archer, x, y);
    }
    else if (role == "Zombie" || role == "zombie") {
        unit = undeadFactory.createUnit(UnitRole::Zombie, x, y);
    }
    else if (role == "Skeleton" || role == "skeleton") {
        unit = undeadFactory.createUnit(UnitRole::Skeleton, x, y);
    }
    else if (role == "Wolf" || role == "wolf") {
        unit = animalFactory.createUnit(UnitRole::Wolf, x, y);
    }
    else if (role == "Bear" || role == "bear") {
        unit = animalFactory.createUnit(UnitRole::Bear, x, y);
    }

    if (!unit) {
        return nullptr;
    }

    unit->setId(id);
    unit->setLogger(logger_);
    std::shared_ptr<Unit> sharedUnit = std::move(unit);
    units_.push_back(sharedUnit);

    std::ostringstream oss;
    oss << "Created: " << *sharedUnit;
    logEvent(LogLevel::INFO, oss.str());
    return sharedUnit;
}

Unit* Base::createUnit(GameField& field, UnitFactory& factory, UnitRole role, int x, int y) {
    if (isDestroyed()) {
        logEvent(LogLevel::ERROR, "Cannot create unit: base is destroyed");
        return nullptr;
    }
    auto unit = factory.createUnit(role, x, y);
    if (!unit) {
        return nullptr;
    }
    unit->setLogger(logger_);
    Unit* rawPtr = unit.get();
    if (!field.addUnit(std::move(unit))) {
        logEvent(LogLevel::WARNING, "Failed to place unit on GameField at (" +
            std::to_string(x) + "," + std::to_string(y) + ")");
        return nullptr;
    }
    std::ostringstream oss;
    oss << "Created: " << *rawPtr;
    logEvent(LogLevel::INFO, oss.str());
    return rawPtr;
}

const std::vector<std::shared_ptr<Unit>>& Base::getUnits() const {
    return units_;
}