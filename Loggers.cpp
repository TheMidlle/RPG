#include "Loggers.h"
#include "Formatters.h"
#include <iostream>
#include <stdexcept>
#include <utility>

void NullLogger::log(const LogEvent&) {
    // Отключённое логирование — ничего не делаем
}

void NullLogger::setFormatter(std::shared_ptr<ILogFormatter>) {
}

ConsoleLogger::ConsoleLogger(std::shared_ptr<ILogFormatter> formatter)
    : formatter_(formatter ? std::move(formatter) : std::make_shared<TextFormatter>()) {
}

void ConsoleLogger::log(const LogEvent& event) {
    if (formatter_) {
        std::cout << formatter_->format(event) << "\n";
    }
}

void ConsoleLogger::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    if (formatter) {
        formatter_ = std::move(formatter);
    }
}

FileLogger::FileLogger(const std::string& filename, std::shared_ptr<ILogFormatter> formatter)
    : filename_(filename),
    file_(filename, std::ios::app),
    formatter_(formatter ? std::move(formatter) : std::make_shared<TextFormatter>()) {
    if (!file_.is_open()) {
        throw std::runtime_error("Не удалось открыть файл логов: " + filename_);
    }
}

FileLogger::~FileLogger() {
    if (file_.is_open()) {
        file_.close();
    }
}

void FileLogger::log(const LogEvent& event) {
    if (!file_.is_open()) {
        throw std::runtime_error("Файл логов закрыт: " + filename_);
    }
    if (formatter_) {
        file_ << formatter_->format(event) << "\n";
        file_.flush();
        if (file_.fail()) {
            throw std::runtime_error("Ошибка записи в файл логов: " + filename_);
        }
    }
}

void FileLogger::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    if (formatter) {
        formatter_ = std::move(formatter);
    }
}