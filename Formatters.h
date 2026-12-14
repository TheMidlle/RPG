#pragma once
#include <memory>
#include <string>
#include "ILogFormatter.h"

class TextFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
};

class JsonFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
private:
    static std::string escapeJson(const std::string& str);
};

class CsvFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
private:
    static std::string sanitizeCsv(const std::string& str);
};

std::shared_ptr<ILogFormatter> createFormatter(const std::string& type);