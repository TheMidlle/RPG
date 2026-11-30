#include "UnitEvent.h"
#include <chrono>
#include <ctime>
#include <sstream>
#include <iomanip>

namespace {
    std::string currentTimestamp() {
        using clock = std::chrono::system_clock;
        auto now = clock::now();
        std::time_t tt = clock::to_time_t(now);
        std::tm tmBuf{};
#if defined(_WIN32)
        localtime_s(&tmBuf, &tt);
#else
        localtime_r(&tt, &tmBuf);
#endif
        std::ostringstream oss;
        oss << std::put_time(&tmBuf, "%H:%M:%S");
        return oss.str();
    }
}

UnitEvent makeUnitEvent(UnitEventType type, const Unit* unit, int amount = 0) {
    return UnitEvent{ type, unit, amount, currentTimestamp() };
}