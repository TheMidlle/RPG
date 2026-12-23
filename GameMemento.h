#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include "SaveData.h"

class GameMemento {
public:
    static constexpr const char* SIGNATURE = "GAME_SAVE_V1";
    static constexpr uint32_t VERSION = 1;

    GameMemento(
        GameProgressData progress,
        BaseData base,
        MapData map,
        std::vector<UnitData> units,
        std::vector<NeutralObjectData> neutrals,
        uint32_t version = VERSION,
        uint32_t checksum = 0
    );

    const GameProgressData& getProgress() const;
    const BaseData& getBase() const;
    const MapData& getMap() const;
    const std::vector<UnitData>& getUnits() const;
    const std::vector<NeutralObjectData>& getNeutrals() const;
    uint32_t getVersion() const;
    uint32_t getChecksum() const;
    void setChecksum(uint32_t checksum);

    std::string serializeBody() const;
    static GameMemento deserializeBody(const std::string& body, uint32_t version = VERSION, uint32_t checksum = 0);

private:
    GameProgressData progress_;
    BaseData base_;
    MapData map_;
    std::vector<UnitData> units_;
    std::vector<NeutralObjectData> neutrals_;
    uint32_t version_ = VERSION;
    uint32_t checksum_ = 0;
};