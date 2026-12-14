#include "Formatters.h"
#include <cctype>
#include <sstream>
#include <stdexcept>

std::string TextFormatter::format(const LogEvent& event) const {
    std::ostringstream oss;
    oss << "[" << event.timestamp << "] "
        << "[" << logLevelToString(event.level) << "] "
        << "[" << event.source << "] "
        << event.message;
    return oss.str();
}

std::string JsonFormatter::escapeJson(const std::string& str) {
    std::string out;
    out.reserve(str.size());
    for (char c : str) {
        switch (c) {
        case '\"': out += "\\\""; break;
        case '\\': out += "\\\\"; break;
        case '\n': out += "\\n";  break;
        case '\r': out += "\\r";  break;
        case '\t': out += "\\t";  break;
        default:   out += c;      break;
        }
    }
    return out;
}

std::string JsonFormatter::format(const LogEvent& event) const {
    std::ostringstream oss;
    oss << "{\"timestamp\":\"" << escapeJson(event.timestamp) << "\","
        << "\"level\":\"" << logLevelToString(event.level) << "\","
        << "\"source\":\"" << escapeJson(event.source) << "\","
        << "\"message\":\"" << escapeJson(event.message) << "\"}";
    return oss.str();
}

std::string CsvFormatter::sanitizeCsv(const std::string& str) {
    std::string out = str;
    for (char& c : out) {
        if (c == ';' || c == '\n' || c == '\r') {
            c = ' ';
        }
    }
    return out;
}

std::string CsvFormatter::format(const LogEvent& event) const {
    std::ostringstream oss;
    oss << sanitizeCsv(event.timestamp) << ";"
        << logLevelToString(event.level) << ";"
        << sanitizeCsv(event.source) << ";"
        << sanitizeCsv(event.message);
    return oss.str();
}

std::shared_ptr<ILogFormatter> createFormatter(const std::string& type) {
    std::string t = type;
    for (char& c : t) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    if (t == "text") return std::make_shared<TextFormatter>();
    if (t == "json") return std::make_shared<JsonFormatter>();
    if (t == "csv")  return std::make_shared<CsvFormatter>();
    throw std::invalid_argument("Неизвестный формат логов: " + type);
}