#include "command.h"
#include "GameMediator.h"
#include <utility>

CreateUnitCommand::CreateUnitCommand(GameMediator& mediator, std::string role, int x, int y)
    : mediator_(mediator), role_(std::move(role)), x_(x), y_(y) {
}
std::string CreateUnitCommand::execute() { return mediator_.createUnit(role_, x_, y_); }

MoveUnitCommand::MoveUnitCommand(GameMediator& mediator, int unitId, int toX, int toY)
    : mediator_(mediator), unitId_(unitId), toX_(toX), toY_(toY) {
}
std::string MoveUnitCommand::execute() { return mediator_.moveUnit(unitId_, toX_, toY_); }

AttackCommand::AttackCommand(GameMediator& mediator, int attackerId, int targetId)
    : mediator_(mediator), attackerId_(attackerId), targetId_(targetId) {
}
std::string AttackCommand::execute() { return mediator_.attack(attackerId_, targetId_); }

CollectResourceCommand::CollectResourceCommand(GameMediator& mediator, int unitId, int sourceId)
    : mediator_(mediator), unitId_(unitId), sourceId_(sourceId) {
}
std::string CollectResourceCommand::execute() { return mediator_.collectResource(unitId_, sourceId_); }

HealCommand::HealCommand(GameMediator& mediator, int healerId, int targetId)
    : mediator_(mediator), healerId_(healerId), targetId_(targetId) {
}
std::string HealCommand::execute() { return mediator_.heal(healerId_, targetId_); }

BuildBuildingCommand::BuildBuildingCommand(GameMediator& mediator, std::string buildingType, int x, int y)
    : mediator_(mediator), buildingType_(std::move(buildingType)), x_(x), y_(y) {
}
std::string BuildBuildingCommand::execute() { return mediator_.buildBuilding(buildingType_, x_, y_); }

ResearchCommand::ResearchCommand(GameMediator& mediator, std::string upgradeName)
    : mediator_(mediator), upgradeName_(std::move(upgradeName)) {
}
std::string ResearchCommand::execute() { return mediator_.research(upgradeName_); }

DistributeResourcesCommand::DistributeResourcesCommand(
    GameMediator& mediator, std::string resourceName, std::string targetName, int amount)
    : mediator_(mediator), resourceName_(std::move(resourceName)), targetName_(std::move(targetName)), amount_(amount) {
}
std::string DistributeResourcesCommand::execute() {
    return mediator_.distributeResources(resourceName_, targetName_, amount_);
}

ProduceUnitCommand::ProduceUnitCommand(GameMediator& mediator, std::string role, int buildingId)
    : mediator_(mediator), role_(std::move(role)), buildingId_(buildingId) {
}
std::string ProduceUnitCommand::execute() { return mediator_.produceUnit(role_, buildingId_); }

StatsCommand::StatsCommand(const GameMediator& mediator, std::string scope)
    : mediator_(mediator), scope_(std::move(scope)) {
}
std::string StatsCommand::execute() { return mediator_.getStats(scope_); }

SetLoggerCommand::SetLoggerCommand(GameMediator& mediator, std::string type, std::string filename)
    : mediator_(mediator), type_(std::move(type)), filename_(std::move(filename)) {
}
std::string SetLoggerCommand::execute() { return mediator_.setLoggerMode(type_, filename_); }

SetFormatCommand::SetFormatCommand(GameMediator& mediator, std::string formatType)
    : mediator_(mediator), formatType_(std::move(formatType)) {
}
std::string SetFormatCommand::execute() { return mediator_.setLogFormat(formatType_); }

SaveCommand::SaveCommand(GameMediator& mediator, std::string filename)
    : mediator_(mediator), filename_(std::move(filename)) {
}
std::string SaveCommand::execute() { return mediator_.saveCommand(filename_); }

LoadCommand::LoadCommand(GameMediator& mediator, std::string filename)
    : mediator_(mediator), filename_(std::move(filename)) {
}
std::string LoadCommand::execute() { return mediator_.loadCommand(filename_); }