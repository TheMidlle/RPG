#pragma once
#include <fstream>
#include <memory>
#include <string>
#include "ILogger.h"

class NullLogger : public ILogger {
public:
    void log(const LogEvent& event) override;
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;
};

class ConsoleLogger : public ILogger {
private:
    std::shared_ptr<ILogFormatter> formatter_;
public:
    explicit ConsoleLogger(std::shared_ptr<ILogFormatter> formatter = nullptr);
    void log(const LogEvent& event) override;
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;
};

class FileLogger : public ILogger {
private:
    std::string filename_;
    std::ofstream file_;
    std::shared_ptr<ILogFormatter> formatter_;
public:
    explicit FileLogger(const std::string& filename, std::shared_ptr<ILogFormatter> formatter = nullptr);
    ~FileLogger() override;

    FileLogger(const FileLogger&) = delete;
    FileLogger& operator=(const FileLogger&) = delete;

    void log(const LogEvent& event) override;
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;
};