#pragma once

#include <memory>
#include <string>

class GameMediator;

class SaveHandler {
public:
    explicit SaveHandler(std::shared_ptr<GameMediator> mediator);
    void setNext(std::shared_ptr<SaveHandler> next);
    bool handle(const std::string& commandLine);

private:
    std::shared_ptr<GameMediator> mediator_;
    std::shared_ptr<SaveHandler> next_;
};

class LoadHandler {
public:
    explicit LoadHandler(std::shared_ptr<GameMediator> mediator);
    void setNext(std::shared_ptr<LoadHandler> next);
    bool handle(const std::string& commandLine);

private:
    std::shared_ptr<GameMediator> mediator_;
    std::shared_ptr<LoadHandler> next_;
};