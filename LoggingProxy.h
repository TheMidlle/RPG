#pragma once
#include <memory>
#include <string>
#include "ILogger.h"

class LoggingProxy : public ILogger {
private:
    std::unique_ptr<ILogger> currentLogger_;
    std::shared_ptr<ILogFormatter> formatter_;

public:
    LoggingProxy();
    LoggingProxy(std::unique_ptr<ILogger> logger, std::shared_ptr<ILogFormatter> formatter);

    void log(const LogEvent& event) override;
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;
    void setLogger(std::unique_ptr<ILogger> logger);

    void setLoggerFromString(const std::string& type, const std::string& filename = "game_log.json");
    void setFormatterFromString(const std::string& type);
};