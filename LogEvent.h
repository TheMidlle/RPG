#pragma once
#include <string>
#ifdef ERROR
#undef ERROR
#endif
#ifdef ALERT
#undef ALERT
#endif

enum class LogLevel {
    INFO,
    WARNING,
    ERROR,
    ALERT
};

inline std::string logLevelToString(LogLevel level) {
    switch (level) {
    case LogLevel::INFO:    return "INFO";
    case LogLevel::WARNING: return "WARNING";
    case LogLevel::ERROR:   return "ERROR";
    case LogLevel::ALERT:   return "ALERT";
    default:                return "INFO";
    }
}

struct LogEvent {
    std::string timestamp;
    LogLevel level;
    std::string source;
    std::string message;

    LogEvent(LogLevel lvl, std::string src, std::string msg, std::string ts = "");
    static std::string getCurrentTimestamp();
};