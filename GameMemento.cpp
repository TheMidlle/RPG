#include "GameMemento.h"
#include <cctype>
#include <iomanip>
#include <map>
#include <sstream>
#include <stdexcept>
#include <variant>

namespace {
    int defaultNeutralValue(const std::string& type) {
        if (type == "TreasureChest") return 25;
        if (type == "Trap") return 12;
        if (type == "Altar") return 5;
        if (type == "EnergySource") return 20;
        return 0;
    }

    std::string jsonEscape(const std::string& s) {
        std::string out;
        out.reserve(s.size() + 2);
        for (unsigned char c : s) {
            switch (c) {
            case '\"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b"; break;
            case '\f': out += "\\f"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (c < 0x20) {
                    std::ostringstream hex;
                    hex << "\\u" << std::hex << std::setw(4) << std::setfill('0') << static_cast<int>(c);
                    out += hex.str();
                }
                else {
                    out.push_back(static_cast<char>(c));
                }
                break;
            }
        }
        return out;
    }

    void writeJsonStringArray(std::ostringstream& oss, const std::vector<std::string>& items) {
        oss << "[";
        for (size_t i = 0; i < items.size(); ++i) {
            if (i > 0) oss << ", ";
            oss << "\"" << jsonEscape(items[i]) << "\"";
        }
        oss << "]";
    }

    struct JsonValue;
    using JsonObject = std::map<std::string, JsonValue>;
    using JsonArray = std::vector<JsonValue>;

    struct JsonValue {
        std::variant<std::nullptr_t, bool, long long, std::string, JsonArray, JsonObject> data = nullptr;

        bool isBool() const { return std::holds_alternative<bool>(data); }
        bool isInt() const { return std::holds_alternative<long long>(data); }
        bool isString() const { return std::holds_alternative<std::string>(data); }
        bool isArray() const { return std::holds_alternative<JsonArray>(data); }
        bool isObject() const { return std::holds_alternative<JsonObject>(data); }

        bool asBool() const {
            if (!isBool()) throw std::runtime_error("JSON type error: expected boolean");
            return std::get<bool>(data);
        }
        int asInt() const {
            if (!isInt()) throw std::runtime_error("JSON type error: expected integer");
            return static_cast<int>(std::get<long long>(data));
        }
        const std::string& asString() const {
            if (!isString()) throw std::runtime_error("JSON type error: expected string");
            return std::get<std::string>(data);
        }
        const JsonArray& asArray() const {
            if (!isArray()) throw std::runtime_error("JSON type error: expected array");
            return std::get<JsonArray>(data);
        }
        const JsonObject& asObject() const {
            if (!isObject()) throw std::runtime_error("JSON type error: expected object");
            return std::get<JsonObject>(data);
        }
    };

    class JsonParser {
    public:
        explicit JsonParser(const std::string& src) : src_(src) {}

        JsonValue parse() {
            skipWs();
            JsonValue val = parseValue();
            skipWs();
            if (pos_ != src_.size()) {
                throw std::runtime_error("JSON parse error: unexpected trailing characters");
            }
            return val;
        }

    private:
        const std::string& src_;
        size_t pos_ = 0;

        void skipWs() {
            while (pos_ < src_.size() && std::isspace(static_cast<unsigned char>(src_[pos_]))) {
                ++pos_;
            }
        }

        char peek() const {
            return pos_ < src_.size() ? src_[pos_] : '\0';
        }

        char get() {
            if (pos_ >= src_.size()) throw std::runtime_error("JSON parse error: unexpected end of input");
            return src_[pos_++];
        }

        void expect(char ch) {
            skipWs();
            if (get() != ch) {
                throw std::runtime_error(std::string("JSON parse error: expected '") + ch + "'");
            }
        }

        JsonValue parseValue() {
            skipWs();
            char c = peek();
            if (c == '{') return parseObject();
            if (c == '[') return parseArray();
            if (c == '\"') return JsonValue{ parseString() };
            if (c == 't' || c == 'f') return JsonValue{ parseBool() };
            if (c == 'n') { parseNull(); return JsonValue{ nullptr }; }
            if (c == '-' || std::isdigit(static_cast<unsigned char>(c))) return JsonValue{ parseInt() };
            throw std::runtime_error("JSON parse error: invalid value");
        }

        JsonValue parseObject() {
            expect('{');
            JsonObject obj;
            skipWs();
            if (peek() == '}') {
                ++pos_;
                return JsonValue{ std::move(obj) };
            }
            while (true) {
                skipWs();
                std::string key = parseString();
                expect(':');
                obj[std::move(key)] = parseValue();
                skipWs();
                char next = get();
                if (next == '}') break;
                if (next != ',') {
                    throw std::runtime_error("JSON parse error: expected ',' or '}' in object");
                }
            }
            return JsonValue{ std::move(obj) };
        }

        JsonValue parseArray() {
            expect('[');
            JsonArray arr;
            skipWs();
            if (peek() == ']') {
                ++pos_;
                return JsonValue{ std::move(arr) };
            }
            while (true) {
                arr.push_back(parseValue());
                skipWs();
                char next = get();
                if (next == ']') break;
                if (next != ',') {
                    throw std::runtime_error("JSON parse error: expected ',' or ']' in array");
                }
            }
            return JsonValue{ std::move(arr) };
        }

        std::string parseString() {
            expect('\"');
            std::string out;
            while (pos_ < src_.size()) {
                char c = get();
                if (c == '\"') return out;
                if (c == '\\') {
                    char esc = get();
                    switch (esc) {
                    case '\"': out.push_back('\"'); break;
                    case '\\': out.push_back('\\'); break;
                    case '/': out.push_back('/'); break;
                    case 'b': out.push_back('\b'); break;
                    case 'f': out.push_back('\f'); break;
                    case 'n': out.push_back('\n'); break;
                    case 'r': out.push_back('\r'); break;
                    case 't': out.push_back('\t'); break;
                    default: throw std::runtime_error("JSON parse error: unsupported escape sequence");
                    }
                }
                else {
                    out.push_back(c);
                }
            }
            throw std::runtime_error("JSON parse error: unterminated string");
        }

        bool parseBool() {
            if (src_.compare(pos_, 4, "true") == 0) {
                pos_ += 4;
                return true;
            }
            if (src_.compare(pos_, 5, "false") == 0) {
                pos_ += 5;
                return false;
            }
            throw std::runtime_error("JSON parse error: invalid boolean");
        }

        void parseNull() {
            if (src_.compare(pos_, 4, "null") == 0) {
                pos_ += 4;
                return;
            }
            throw std::runtime_error("JSON parse error: invalid null");
        }

        long long parseInt() {
            size_t start = pos_;
            if (peek() == '-') ++pos_;
            if (!std::isdigit(static_cast<unsigned char>(peek()))) {
                throw std::runtime_error("JSON parse error: invalid number");
            }
            while (pos_ < src_.size() && std::isdigit(static_cast<unsigned char>(src_[pos_]))) {
                ++pos_;
            }
            return std::stoll(src_.substr(start, pos_ - start));
        }
    };

    const JsonValue& requireField(const JsonObject& obj, const std::string& key) {
        auto it = obj.find(key);
        if (it == obj.end()) {
            throw std::runtime_error("JSON validation error: missing field '" + key + "'");
        }
        return it->second;
    }

    int getOptionalInt(const JsonObject& obj, const std::string& key, int fallback) {
        auto it = obj.find(key);
        return it == obj.end() ? fallback : it->second.asInt();
    }

    std::string getOptionalString(const JsonObject& obj, const std::string& key, const std::string& fallback = "") {
        auto it = obj.find(key);
        return it == obj.end() ? fallback : it->second.asString();
    }
}

GameMemento::GameMemento(
    GameProgressData progress,
    BaseData base,
    MapData map,
    std::vector<UnitData> units,
    std::vector<NeutralObjectData> neutrals,
    uint32_t version,
    uint32_t checksum
)
    : progress_(std::move(progress)),
    base_(std::move(base)),
    map_(std::move(map)),
    units_(std::move(units)),
    neutrals_(std::move(neutrals)),
    version_(version),
    checksum_(checksum) {
}

const GameProgressData& GameMemento::getProgress() const { return progress_; }
const BaseData& GameMemento::getBase() const { return base_; }
const MapData& GameMemento::getMap() const { return map_; }
const std::vector<UnitData>& GameMemento::getUnits() const { return units_; }
const std::vector<NeutralObjectData>& GameMemento::getNeutrals() const { return neutrals_; }
uint32_t GameMemento::getVersion() const { return version_; }
uint32_t GameMemento::getChecksum() const { return checksum_; }
void GameMemento::setChecksum(uint32_t checksum) { checksum_ = checksum; }

std::string GameMemento::serializeBody() const {
    std::ostringstream oss;
    oss << "{\n";
    oss << "  \"progress\": {\n";
    oss << "    \"turn\": " << progress_.turn << ",\n";
    oss << "    \"score\": " << progress_.score << ",\n";
    oss << "    \"resources\": " << progress_.resources << ",\n";
    oss << "    \"currentResearch\": \"" << jsonEscape(progress_.currentResearch) << "\",\n";
    oss << "    \"researchProgress\": " << progress_.researchProgress << ",\n";
    oss << "    \"productionQueue\": ";
    writeJsonStringArray(oss, progress_.productionQueue);
    oss << ",\n";
    oss << "    \"activeMissions\": ";
    writeJsonStringArray(oss, progress_.activeMissions);
    oss << "\n";
    oss << "  },\n";

    oss << "  \"base\": {\n";
    oss << "    \"hp\": " << base_.hp << ",\n";
    oss << "    \"maxHp\": " << base_.maxHp << ",\n";
    oss << "    \"x\": " << base_.x << ",\n";
    oss << "    \"y\": " << base_.y << ",\n";
    oss << "    \"resources\": " << base_.resources << ",\n";
    oss << "    \"buildings\": [";
    for (size_t i = 0; i < base_.buildings.size(); ++i) {
        const auto& b = base_.buildings[i];
        if (i > 0) oss << ",";
        oss << "\n      {\"id\": " << b.id
            << ", \"type\": \"" << jsonEscape(b.type)
            << "\", \"owner\": \"" << jsonEscape(b.owner)
            << "\", \"x\": " << b.x
            << ", \"y\": " << b.y
            << ", \"level\": " << b.level
            << ", \"health\": " << b.health
            << ", \"buildProgress\": " << b.buildProgress << "}";
    }
    if (!base_.buildings.empty()) oss << "\n    ";
    oss << "]\n";
    oss << "  },\n";

    oss << "  \"map\": {\n";
    oss << "    \"width\": " << map_.width << ",\n";
    oss << "    \"height\": " << map_.height << ",\n";
    oss << "    \"tiles\": ";
    writeJsonStringArray(oss, map_.tiles);
    oss << "\n";
    oss << "  },\n";

    oss << "  \"units\": [";
    for (size_t i = 0; i < units_.size(); ++i) {
        const auto& u = units_[i];
        if (i > 0) oss << ",";
        oss << "\n    {\"id\": " << u.id
            << ", \"role\": \"" << jsonEscape(u.role)
            << "\", \"x\": " << u.x
            << ", \"y\": " << u.y
            << ", \"hp\": " << u.hp
            << ", \"atk\": " << u.atk
            << ", \"armor\": " << u.armor << "}";
    }
    if (!units_.empty()) oss << "\n  ";
    oss << "],\n";

    oss << "  \"neutrals\": [";
    for (size_t i = 0; i < neutrals_.size(); ++i) {
        const auto& n = neutrals_[i];
        if (i > 0) oss << ",";
        oss << "\n    {\"id\": " << n.id
            << ", \"type\": \"" << jsonEscape(n.type)
            << "\", \"x\": " << n.x
            << ", \"y\": " << n.y
            << ", \"used\": " << (n.used ? "true" : "false")
            << ", \"value\": " << n.value << "}";
    }
    if (!neutrals_.empty()) oss << "\n  ";
    oss << "]\n";
    oss << "}\n";
    return oss.str();
}

GameMemento GameMemento::deserializeBody(const std::string& body, uint32_t version, uint32_t checksum) {
    JsonParser parser(body);
    JsonValue rootValue = parser.parse();
    const JsonObject& root = rootValue.asObject();

    const JsonObject& progObj = requireField(root, "progress").asObject();
    GameProgressData progress{};
    progress.turn = requireField(progObj, "turn").asInt();
    progress.score = requireField(progObj, "score").asInt();
    progress.resources = requireField(progObj, "resources").asInt();
    progress.currentResearch = getOptionalString(progObj, "currentResearch");
    progress.researchProgress = getOptionalInt(progObj, "researchProgress", 0);
    if (auto it = progObj.find("productionQueue"); it != progObj.end()) {
        for (const auto& item : it->second.asArray()) {
            progress.productionQueue.push_back(item.asString());
        }
    }
    if (auto it = progObj.find("activeMissions"); it != progObj.end()) {
        for (const auto& item : it->second.asArray()) {
            progress.activeMissions.push_back(item.asString());
        }
    }

    const JsonObject& baseObj = requireField(root, "base").asObject();
    BaseData base{};
    base.hp = requireField(baseObj, "hp").asInt();
    base.maxHp = requireField(baseObj, "maxHp").asInt();
    base.x = requireField(baseObj, "x").asInt();
    base.y = requireField(baseObj, "y").asInt();
    base.resources = getOptionalInt(baseObj, "resources", 0);
    if (auto it = baseObj.find("buildings"); it != baseObj.end()) {
        for (const auto& item : it->second.asArray()) {
            const JsonObject& bObj = item.asObject();
            BuildingData b{};
            b.id = requireField(bObj, "id").asInt();
            b.type = requireField(bObj, "type").asString();
            b.owner = getOptionalString(bObj, "owner", "Player");
            b.x = requireField(bObj, "x").asInt();
            b.y = requireField(bObj, "y").asInt();
            b.level = getOptionalInt(bObj, "level", 1);
            b.health = getOptionalInt(bObj, "health", 100);
            b.buildProgress = getOptionalInt(bObj, "buildProgress", 100);
            base.buildings.push_back(std::move(b));
        }
    }

    const JsonObject& mapObj = requireField(root, "map").asObject();
    MapData map{};
    map.width = requireField(mapObj, "width").asInt();
    map.height = requireField(mapObj, "height").asInt();
    if (map.width < 0 || map.height < 0) {
        throw std::runtime_error("Invalid negative map dimensions in JSON");
    }
    for (const auto& tile : requireField(mapObj, "tiles").asArray()) {
        map.tiles.push_back(tile.asString());
    }
    if (static_cast<long long>(map.width) * static_cast<long long>(map.height) !=
        static_cast<long long>(map.tiles.size())) {
        throw std::runtime_error("MAP tile count does not match dimensions");
    }

    std::vector<UnitData> units;
    for (const auto& item : requireField(root, "units").asArray()) {
        const JsonObject& uObj = item.asObject();
        UnitData u{};
        u.id = requireField(uObj, "id").asInt();
        u.role = requireField(uObj, "role").asString();
        u.x = requireField(uObj, "x").asInt();
        u.y = requireField(uObj, "y").asInt();
        u.hp = requireField(uObj, "hp").asInt();
        u.atk = requireField(uObj, "atk").asInt();
        u.armor = getOptionalInt(uObj, "armor", 0);
        units.push_back(std::move(u));
    }

    std::vector<NeutralObjectData> neutrals;
    for (const auto& item : requireField(root, "neutrals").asArray()) {
        const JsonObject& nObj = item.asObject();
        NeutralObjectData n{};
        n.id = requireField(nObj, "id").asInt();
        n.type = requireField(nObj, "type").asString();
        n.x = requireField(nObj, "x").asInt();
        n.y = requireField(nObj, "y").asInt();
        n.used = requireField(nObj, "used").asBool();
        n.value = getOptionalInt(nObj, "value", defaultNeutralValue(n.type));
        neutrals.push_back(std::move(n));
    }

    return GameMemento(progress, base, map, std::move(units), std::move(neutrals), version, checksum);
}
