#include "LogEvent.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <utility>

LogEvent::LogEvent(LogLevel lvl, std::string src, std::string msg, std::string ts)
    : timestamp(ts.empty() ? getCurrentTimestamp() : std::move(ts)),
    level(lvl),
    source(std::move(src)),
    message(std::move(msg)) {
}

std::string LogEvent::getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tmBuf{};
#ifdef _WIN32
    localtime_s(&tmBuf, &t);
#else
    localtime_r(&t, &tmBuf);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tmBuf, "%Y-%m-%dT%H:%M:%S");
    return oss.str();
}