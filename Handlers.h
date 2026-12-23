#pragma once
#include <string>
#include "Handler.h"

class GameMediator;

class CreateHandler : public Handler {
public:
    explicit CreateHandler(GameMediator& mediator);
    std::string handle(const std::string& cmd) override;
private:
    GameMediator& mediator_;
};

class MoveHandler : public Handler {
public:
    explicit MoveHandler(GameMediator& mediator);
    std::string handle(const std::string& cmd) override;
private:
    GameMediator& mediator_;
};

class AttackHandler : public Handler {
public:
    explicit AttackHandler(GameMediator& mediator);
    std::string handle(const std::string& cmd) override;
private:
    GameMediator& mediator_;
};

class CollectHandler : public Handler {
public:
    explicit CollectHandler(GameMediator& mediator);
    std::string handle(const std::string& cmd) override;
private:
    GameMediator& mediator_;
};

class HealHandler : public Handler {
public:
    explicit HealHandler(GameMediator& mediator);
    std::string handle(const std::string& cmd) override;
private:
    GameMediator& mediator_;
};

class BuildHandler : public Handler {
public:
    explicit BuildHandler(GameMediator& mediator);
    std::string handle(const std::string& cmd) override;
private:
    GameMediator& mediator_;
};

class ResearchHandler : public Handler {
public:
    explicit ResearchHandler(GameMediator& mediator);
    std::string handle(const std::string& cmd) override;
private:
    GameMediator& mediator_;
};

class DistributeHandler : public Handler {
public:
    explicit DistributeHandler(GameMediator& mediator);
    std::string handle(const std::string& cmd) override;
private:
    GameMediator& mediator_;
};

class ProduceHandler : public Handler {
public:
    explicit ProduceHandler(GameMediator& mediator);
    std::string handle(const std::string& cmd) override;
private:
    GameMediator& mediator_;
};

class StatsHandler : public Handler {
public:
    explicit StatsHandler(const GameMediator& mediator);
    std::string handle(const std::string& cmd) override;
private:
    const GameMediator& mediator_;
};

class SetLoggerHandler : public Handler {
public:
    explicit SetLoggerHandler(GameMediator& mediator);
    std::string handle(const std::string& cmd) override;
private:
    GameMediator& mediator_;
};

class SetFormatHandler : public Handler {
public:
    explicit SetFormatHandler(GameMediator& mediator);
    std::string handle(const std::string& cmd) override;
private:
    GameMediator& mediator_;
};

class HelpHandler : public Handler {
public:
    std::string handle(const std::string& cmd) override;
};

class SaveHandler : public Handler {
public:
    explicit SaveHandler(GameMediator& mediator);
    std::string handle(const std::string& cmd) override;
private:
    GameMediator& mediator_;
};

class LoadHandler : public Handler {
public:
    explicit LoadHandler(GameMediator& mediator);
    std::string handle(const std::string& cmd) override;
private:
    GameMediator& mediator_;
};