#include "LoggingProxy.h"
#include "Loggers.h"
#include "Formatters.h"
#include <cctype>
#include <stdexcept>
#include <utility>

namespace {
    std::string toLowerStr(std::string s) {
        for (char& c : s) {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
        return s;
    }
}

LoggingProxy::LoggingProxy()
    : formatter_(std::make_shared<TextFormatter>()) {
    currentLogger_ = std::make_unique<ConsoleLogger>(formatter_);
}

LoggingProxy::LoggingProxy(std::unique_ptr<ILogger> logger, std::shared_ptr<ILogFormatter> formatter)
    : formatter_(formatter ? std::move(formatter) : std::make_shared<TextFormatter>()) {
    if (logger) {
        currentLogger_ = std::move(logger);
        currentLogger_->setFormatter(formatter_);
    }
    else {
        currentLogger_ = std::make_unique<NullLogger>();
    }
}

void LoggingProxy::log(const LogEvent& event) {
    if (currentLogger_) {
        currentLogger_->log(event);
    }
}

void LoggingProxy::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    if (!formatter) return;
    formatter_ = std::move(formatter);
    if (currentLogger_) {
        currentLogger_->setFormatter(formatter_);
    }
}

void LoggingProxy::setLogger(std::unique_ptr<ILogger> logger) {
    if (!logger) return;
    currentLogger_ = std::move(logger);
    currentLogger_->setFormatter(formatter_);
}

void LoggingProxy::setLoggerFromString(const std::string& type, const std::string& filename) {
    std::string t = toLowerStr(type);
    if (t == "console") {
        setLogger(std::make_unique<ConsoleLogger>(formatter_));
    }
    else if (t == "file") {
        setLogger(std::make_unique<FileLogger>(filename.empty() ? "game_log.json" : filename, formatter_));
    }
    else if (t == "null") {
        setLogger(std::make_unique<NullLogger>());
    }
    else {
        throw std::invalid_argument("Неизвестный тип логгера: " + type);
    }
}

void LoggingProxy::setFormatterFromString(const std::string& type) {
    setFormatter(createFormatter(type));
}