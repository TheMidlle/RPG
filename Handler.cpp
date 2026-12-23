#include "Handlers.h"
#include "command.h"
#include "GameMediator.h"
#include <algorithm>
#include <cctype>
#include <sstream>
#include <vector>

namespace {
    std::string trim(const std::string& s) {
        size_t start = 0;
        while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
            ++start;
        }
        size_t end = s.size();
        while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
            --end;
        }
        return s.substr(start, end - start);
    }

    std::string toLower(std::string s) {
        for (char& ch : s) {
            ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        }
        return s;
    }

    bool startsWith(const std::string& str, const std::string& prefix) {
        if (str.size() < prefix.size()) return false;
        return str.compare(0, prefix.size(), prefix) == 0;
    }

    bool parseInt(const std::string& token, int& out) {
        if (token.empty()) return false;
        size_t idx = 0;
        if (token[0] == '-') {
            if (token.size() == 1) return false;
            idx = 1;
        }
        for (; idx < token.size(); ++idx) {
            if (!std::isdigit(static_cast<unsigned char>(token[idx]))) {
                return false;
            }
        }
        try {
            size_t pos = 0;
            long long val = std::stoll(token, &pos, 10);
            if (pos != token.size()) return false;
            out = static_cast<int>(val);
            return true;
        }
        catch (...) {
            return false;
        }
    }

    bool parseCoordsPair(const std::string& token, int& x, int& y) {
        size_t comma = token.find(',');
        if (comma == std::string::npos) return false;
        if (token.find(',', comma + 1) != std::string::npos) return false;
        std::string sx = trim(token.substr(0, comma));
        std::string sy = trim(token.substr(comma + 1));
        return parseInt(sx, x) && parseInt(sy, y);
    }

    std::vector<std::string> splitWords(const std::string& line) {
        std::istringstream iss(line);
        std::vector<std::string> words;
        std::string w;
        while (iss >> w) {
            words.push_back(w);
        }
        return words;
    }
}

CreateHandler::CreateHandler(GameMediator& mediator) : mediator_(mediator) {}

std::string CreateHandler::handle(const std::string& cmd) {
    std::string clean = trim(cmd);
    std::string lower = toLower(clean);
    if (!startsWith(lower, "create unit")) {
        return Handler::handle(cmd);
    }

    auto w = splitWords(clean);
    if (w.size() != 5 || toLower(w[3]) != "at") {
        return "Ошибка синтаксиса create: используйте 'create unit <тип> at <x>,<y>'";
    }
    int x = 0, y = 0;
    if (!parseCoordsPair(w[4], x, y)) {
        return "Ошибка аргументов create: координаты должны быть в виде '<x>,<y>'";
    }

    CreateUnitCommand command(mediator_, w[2], x, y);
    return command.execute();
}

MoveHandler::MoveHandler(GameMediator& mediator) : mediator_(mediator) {}

std::string MoveHandler::handle(const std::string& cmd) {
    std::string clean = trim(cmd);
    std::string lower = toLower(clean);
    if (!startsWith(lower, "move unit")) {
        return Handler::handle(cmd);
    }

    auto w = splitWords(clean);
    if (w.size() != 5 || toLower(w[3]) != "to") {
        return "Ошибка синтаксиса move: используйте 'move unit <id> to <x>,<y>'";
    }
    int id = 0, x = 0, y = 0;
    if (!parseInt(w[2], id) || !parseCoordsPair(w[4], x, y)) {
        return "Ошибка аргументов move: укажите целый ID и координаты '<x>,<y>'";
    }

    MoveUnitCommand command(mediator_, id, x, y);
    return command.execute();
}

AttackHandler::AttackHandler(GameMediator& mediator) : mediator_(mediator) {}

std::string AttackHandler::handle(const std::string& cmd) {
    std::string clean = trim(cmd);
    std::string lower = toLower(clean);
    if (!startsWith(lower, "attack unit")) {
        return Handler::handle(cmd);
    }

    auto w = splitWords(clean);
    if (w.size() != 5 || toLower(w[3]) != "target") {
        return "Ошибка синтаксиса attack: используйте 'attack unit <id> target <targetId>'";
    }
    int attackerId = 0, targetId = 0;
    if (!parseInt(w[2], attackerId) || !parseInt(w[4], targetId)) {
        return "Ошибка аргументов attack: ID атакующего и цели должны быть целыми числами";
    }

    AttackCommand command(mediator_, attackerId, targetId);
    return command.execute();
}

CollectHandler::CollectHandler(GameMediator& mediator) : mediator_(mediator) {}

std::string CollectHandler::handle(const std::string& cmd) {
    std::string clean = trim(cmd);
    std::string lower = toLower(clean);
    if (!startsWith(lower, "collect unit")) {
        return Handler::handle(cmd);
    }

    auto w = splitWords(clean);
    if (w.size() != 5 || toLower(w[3]) != "from") {
        return "Ошибка синтаксиса collect: используйте 'collect unit <id> from <sourceId>'";
    }
    int unitId = 0, sourceId = 0;
    if (!parseInt(w[2], unitId) || !parseInt(w[4], sourceId)) {
        return "Ошибка аргументов collect: ID юнита и источника должны быть целыми числами";
    }

    CollectResourceCommand command(mediator_, unitId, sourceId);
    return command.execute();
}

HealHandler::HealHandler(GameMediator& mediator) : mediator_(mediator) {}

std::string HealHandler::handle(const std::string& cmd) {
    std::string clean = trim(cmd);
    std::string lower = toLower(clean);
    if (!startsWith(lower, "heal unit")) {
        return Handler::handle(cmd);
    }

    auto w = splitWords(clean);
    if (w.size() != 5 || toLower(w[3]) != "target") {
        return "Ошибка синтаксиса heal: используйте 'heal unit <healerId> target <targetId>'";
    }
    int healerId = 0, targetId = 0;
    if (!parseInt(w[2], healerId) || !parseInt(w[4], targetId)) {
        return "Ошибка аргументов heal: ID лекаря и цели должны быть целыми числами";
    }

    HealCommand command(mediator_, healerId, targetId);
    return command.execute();
}

BuildHandler::BuildHandler(GameMediator& mediator) : mediator_(mediator) {}

std::string BuildHandler::handle(const std::string& cmd) {
    std::string clean = trim(cmd);
    std::string lower = toLower(clean);
    if (!startsWith(lower, "build")) {
        return Handler::handle(cmd);
    }

    auto w = splitWords(clean);
    if (w.size() != 4 || toLower(w[2]) != "at") {
        return "Ошибка синтаксиса build: используйте 'build <тип-здания> at <x>,<y>'";
    }
    int x = 0, y = 0;
    if (!parseCoordsPair(w[3], x, y)) {
        return "Ошибка аргументов build: координаты должны быть в виде '<x>,<y>'";
    }

    BuildBuildingCommand command(mediator_, w[1], x, y);
    return command.execute();
}

ResearchHandler::ResearchHandler(GameMediator& mediator) : mediator_(mediator) {}

std::string ResearchHandler::handle(const std::string& cmd) {
    std::string clean = trim(cmd);
    std::string lower = toLower(clean);
    if (!startsWith(lower, "research")) {
        return Handler::handle(cmd);
    }

    auto w = splitWords(clean);
    if (w.size() != 2) {
        return "Ошибка синтаксиса research: используйте 'research <улучшение>'";
    }

    ResearchCommand command(mediator_, w[1]);
    return command.execute();
}

DistributeHandler::DistributeHandler(GameMediator& mediator) : mediator_(mediator) {}

std::string DistributeHandler::handle(const std::string& cmd) {
    std::string clean = trim(cmd);
    std::string lower = toLower(clean);
    if (!startsWith(lower, "distribute")) {
        return Handler::handle(cmd);
    }

    auto w = splitWords(clean);
    if (w.size() != 5 || toLower(w[2]) != "to") {
        return "Ошибка синтаксиса distribute: используйте 'distribute <ресурс> to <цель> <кол-во>'";
    }
    int amount = 0;
    if (!parseInt(w[4], amount)) {
        return "Ошибка аргументов distribute: количество должно быть целым числом";
    }

    DistributeResourcesCommand command(mediator_, w[1], w[3], amount);
    return command.execute();
}

ProduceHandler::ProduceHandler(GameMediator& mediator) : mediator_(mediator) {}

std::string ProduceHandler::handle(const std::string& cmd) {
    std::string clean = trim(cmd);
    std::string lower = toLower(clean);
    if (!startsWith(lower, "produce")) {
        return Handler::handle(cmd);
    }

    auto w = splitWords(clean);
    if (w.size() != 4 || toLower(w[2]) != "in") {
        return "Ошибка синтаксиса produce: используйте 'produce <тип> in <buildingId>'";
    }
    int bId = 0;
    if (!parseInt(w[3], bId)) {
        return "Ошибка аргументов produce: ID постройки должен быть целым числом";
    }

    ProduceUnitCommand command(mediator_, w[1], bId);
    return command.execute();
}

StatsHandler::StatsHandler(const GameMediator& mediator) : mediator_(mediator) {}

std::string StatsHandler::handle(const std::string& cmd) {
    std::string clean = trim(cmd);
    std::string lower = toLower(clean);
    if (!startsWith(lower, "stats")) {
        return Handler::handle(cmd);
    }

    auto w = splitWords(clean);
    if (w.size() == 1) {
        StatsCommand command(mediator_, "all");
        return command.execute();
    }
    if (w.size() == 2) {
        std::string scope = toLower(w[1]);
        if (scope == "units" || scope == "buildings" || scope == "resources" || scope == "all") {
            StatsCommand command(mediator_, scope);
            return command.execute();
        }
        return "Ошибка аргументов stats: допустимо stats [units|buildings|resources]";
    }
    return "Ошибка синтаксиса stats: используйте 'stats [units|buildings|resources]'";
}

SetLoggerHandler::SetLoggerHandler(GameMediator& mediator) : mediator_(mediator) {}

std::string SetLoggerHandler::handle(const std::string& cmd) {
    std::string clean = trim(cmd);
    std::string lower = toLower(clean);
    if (!startsWith(lower, "set_logger")) {
        return Handler::handle(cmd);
    }

    auto w = splitWords(clean);
    if (w.size() == 2) {
        SetLoggerCommand command(mediator_, w[1]);
        return command.execute();
    }
    if (w.size() == 3) {
        SetLoggerCommand command(mediator_, w[1], w[2]);
        return command.execute();
    }
    return "Ошибка синтаксиса set_logger: используйте 'set_logger <console|file|null> [filename]'";
}

SetFormatHandler::SetFormatHandler(GameMediator& mediator) : mediator_(mediator) {}

std::string SetFormatHandler::handle(const std::string& cmd) {
    std::string clean = trim(cmd);
    std::string lower = toLower(clean);
    if (!startsWith(lower, "set_format")) {
        return Handler::handle(cmd);
    }

    auto w = splitWords(clean);
    if (w.size() != 2) {
        return "Ошибка синтаксиса set_format: используйте 'set_format <text|json|csv>'";
    }
    SetFormatCommand command(mediator_, w[1]);
    return command.execute();
}

std::string HelpHandler::handle(const std::string& cmd) {
    std::string clean = trim(cmd);
    std::string lower = toLower(clean);
    if (lower != "help") {
        return Handler::handle(cmd);
    }

    return
        "Доступные команды:\n"
        "  create unit <swordsman|archer|zombie|skeleton|wolf|bear> at <x>,<y>\n"
        "  move unit <id> to <x>,<y>\n"
        "  attack unit <id> target <targetId>\n"
        "  collect unit <id> from <sourceId>\n"
        "  heal unit <healerId> target <targetId>\n"
        "  build <barracks|crypt|den> at <x>,<y>\n"
        "  research attack_upgrade\n"
        "  distribute wood to <buildingId|barracks|crypt|den> <amount>\n"
        "  produce <swordsman|archer|zombie|skeleton|wolf|bear> in <buildingId>\n"
        "  stats [units|buildings|resources]\n"
        "  set_logger <console|file|null> [filename]\n"
        "  set_format <text|json|csv>\n"
        "  save [path]\n"
        "  load [path]\n"
        "  help | exit\n";
}

SaveHandler::SaveHandler(GameMediator& mediator) : mediator_(mediator) {}

std::string SaveHandler::handle(const std::string& cmd) {
    std::string clean = trim(cmd);
    auto w = splitWords(clean);
    if (!w.empty() && toLower(w[0]) == "save") {
        if (w.size() > 2) {
            return "Ошибка синтаксиса save: используйте 'save [path]'";
        }
        std::string path = (w.size() == 2) ? w[1] : "savegame.sav";
        SaveCommand command(mediator_, path);
        return command.execute();
    }
    return Handler::handle(cmd);
}

LoadHandler::LoadHandler(GameMediator& mediator) : mediator_(mediator) {}

std::string LoadHandler::handle(const std::string& cmd) {
    std::string clean = trim(cmd);
    auto w = splitWords(clean);
    if (!w.empty() && toLower(w[0]) == "load") {
        if (w.size() > 2) {
            return "Ошибка синтаксиса load: используйте 'load [path]'";
        }
        std::string path = (w.size() == 2) ? w[1] : "savegame.sav";
        LoadCommand command(mediator_, path);
        return command.execute();
    }
    return Handler::handle(cmd);
}