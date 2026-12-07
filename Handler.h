#pragma once
#include <string>

class Handler {
protected:
    Handler* next_ = nullptr;

public:
    virtual ~Handler() = default;

    Handler* setNext(Handler* next) {
        next_ = next;
        return next_;
    }

    virtual std::string handle(const std::string& cmd) {
        if (next_) {
            return next_->handle(cmd);
        }
        return "Ошибка: неизвестная команда";
    }
};