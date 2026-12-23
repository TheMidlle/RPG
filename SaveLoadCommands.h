#pragma once

#include <memory>
#include <string>

class GameMediator;

class SaveCommand {
public:
    SaveCommand(std::shared_ptr<GameMediator> mediator, std::string path);
    void execute();

private:
    std::shared_ptr<GameMediator> mediator_;
    std::string path_;
};

class LoadCommand {
public:
    LoadCommand(std::shared_ptr<GameMediator> mediator, std::string path);
    void execute();

private:
    std::shared_ptr<GameMediator> mediator_;
    std::string path_;
};