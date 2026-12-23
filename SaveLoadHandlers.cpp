#include "SaveLoadHandlers.h"
#include <sstream>
#include "SaveLoadCommands.h"

SaveHandler::SaveHandler(std::shared_ptr<GameMediator> mediator)
    : mediator_(std::move(mediator)) {
}

void SaveHandler::setNext(std::shared_ptr<SaveHandler> next) {
    next_ = std::move(next);
}

bool SaveHandler::handle(const std::string& commandLine) {
    std::istringstream iss(commandLine);
    std::string cmd, path;
    if (iss >> cmd && cmd == "save") {
        if (!(iss >> path)) {
            path = "savegame.sav";
        }
        SaveCommand(mediator_, path).execute();
        return true;
    }
    return next_ ? next_->handle(commandLine) : false;
}

LoadHandler::LoadHandler(std::shared_ptr<GameMediator> mediator)
    : mediator_(std::move(mediator)) {
}

void LoadHandler::setNext(std::shared_ptr<LoadHandler> next) {
    next_ = std::move(next);
}

bool LoadHandler::handle(const std::string& commandLine) {
    std::istringstream iss(commandLine);
    std::string cmd, path;
    if (iss >> cmd && cmd == "load") {
        if (!(iss >> path)) {
            path = "savegame.sav";
        }
        LoadCommand(mediator_, path).execute();
        return true;
    }
    return next_ ? next_->handle(commandLine) : false;
}