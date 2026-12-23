#pragma once
#include <string>

class GameMediator;

class Command {
public:
    virtual ~Command() = default;
    virtual std::string execute() = 0;
};

class CreateUnitCommand : public Command {
public:
    CreateUnitCommand(GameMediator& mediator, std::string role, int x, int y);
    std::string execute() override;
private:
    GameMediator& mediator_;
    std::string role_;
    int x_;
    int y_;
};

class MoveUnitCommand : public Command {
public:
    MoveUnitCommand(GameMediator& mediator, int unitId, int toX, int toY);
    std::string execute() override;
private:
    GameMediator& mediator_;
    int unitId_;
    int toX_;
    int toY_;
};

class AttackCommand : public Command {
public:
    AttackCommand(GameMediator& mediator, int attackerId, int targetId);
    std::string execute() override;
private:
    GameMediator& mediator_;
    int attackerId_;
    int targetId_;
};

class CollectResourceCommand : public Command {
public:
    CollectResourceCommand(GameMediator& mediator, int unitId, int sourceId);
    std::string execute() override;
private:
    GameMediator& mediator_;
    int unitId_;
    int sourceId_;
};

class HealCommand : public Command {
public:
    HealCommand(GameMediator& mediator, int healerId, int targetId);
    std::string execute() override;
private:
    GameMediator& mediator_;
    int healerId_;
    int targetId_;
};

class BuildBuildingCommand : public Command {
public:
    BuildBuildingCommand(GameMediator& mediator, std::string buildingType, int x, int y);
    std::string execute() override;
private:
    GameMediator& mediator_;
    std::string buildingType_;
    int x_;
    int y_;
};

class ResearchCommand : public Command {
public:
    ResearchCommand(GameMediator& mediator, std::string upgradeName);
    std::string execute() override;
private:
    GameMediator& mediator_;
    std::string upgradeName_;
};

class DistributeResourcesCommand : public Command {
public:
    DistributeResourcesCommand(GameMediator& mediator, std::string resourceName, std::string targetName, int amount);
    std::string execute() override;
private:
    GameMediator& mediator_;
    std::string resourceName_;
    std::string targetName_;
    int amount_;
};

class ProduceUnitCommand : public Command {
public:
    ProduceUnitCommand(GameMediator& mediator, std::string role, int buildingId);
    std::string execute() override;
private:
    GameMediator& mediator_;
    std::string role_;
    int buildingId_;
};

class StatsCommand : public Command {
public:
    StatsCommand(const GameMediator& mediator, std::string scope = "all");
    std::string execute() override;
private:
    const GameMediator& mediator_;
    std::string scope_;
};

class SetLoggerCommand : public Command {
public:
    SetLoggerCommand(GameMediator& mediator, std::string type, std::string filename = "game_log.json");
    std::string execute() override;
private:
    GameMediator& mediator_;
    std::string type_;
    std::string filename_;
};

class SetFormatCommand : public Command {
public:
    SetFormatCommand(GameMediator& mediator, std::string formatType);
    std::string execute() override;
private:
    GameMediator& mediator_;
    std::string formatType_;
};

class SaveCommand : public Command {
public:
    SaveCommand(GameMediator& mediator, std::string filename);
    std::string execute() override;
private:
    GameMediator& mediator_;
    std::string filename_;
};

class LoadCommand : public Command {
public:
    LoadCommand(GameMediator& mediator, std::string filename);
    std::string execute() override;
private:
    GameMediator& mediator_;
    std::string filename_;
};