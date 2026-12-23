#include "GameSaver.h"
#include <fstream>
#include <stdexcept>
#include "FileValidator.h"
#include "GameEngine.h"

void GameSaver::save(const GameEngine& engine, const std::string& filename) const {
    GameMemento memento = engine.createMemento();
    saveToFile(filename, memento);
}

void GameSaver::saveToFile(const std::string& path, const GameMemento& memento) const {
    std::string body = memento.serializeBody();
    uint32_t checksum = FileValidator::crc32(body);

    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        throw std::runtime_error("Failed to open save file for writing: " + path);
    }

    out << GameMemento::SIGNATURE << " " << memento.getVersion() << " " << checksum << "\n";
    out << body;
    out.flush();

    if (!out.good()) {
        throw std::runtime_error("Failed while writing save file: " + path);
    }
}