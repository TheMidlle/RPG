#include "SaveLoadCommands.h"
#include "GameMediator.h"

SaveCommand::SaveCommand(std::shared_ptr<GameMediator> mediator, std::string path)
    : mediator_(std::move(mediator)), path_(std::move(path)) {
}

void SaveCommand::execute() {
    if (mediator_) {
        mediator_->saveGame(path_);
    }
}

LoadCommand::LoadCommand(std::shared_ptr<GameMediator> mediator, std::string path)
    : mediator_(std::move(mediator)), path_(std::move(path)) {
}

void LoadCommand::execute() {
    if (mediator_) {
        mediator_->loadGame(path_);
    }
}