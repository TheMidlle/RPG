#include "GameLoader.h"
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include "FileValidator.h"

GameMemento GameLoader::load(const std::string& filename) const {
    if (!FileValidator::validate(filename)) {
        // Выполняем детальную проверку, чтобы вернуть точную причину ошибки
        loadFromFile(filename);
        throw std::runtime_error("Save file validation failed: " + filename);
    }
    return loadFromFile(filename);
}

GameMemento GameLoader::loadFromFile(const std::string& path) const {
    std::ifstream in(path, std::ios::binary);
    if (!in.is_open()) {
        throw std::runtime_error("Failed to open save file for reading: " + path);
    }

    std::string headerLine;
    if (!std::getline(in, headerLine)) {
        throw std::runtime_error("Save file is empty or unreadable");
    }

    std::istringstream hdr(headerLine);
    std::string signature;
    uint32_t version = 0;
    uint32_t expectedCrc = 0;
    std::string extra;
    if (!(hdr >> signature >> version >> expectedCrc) || (hdr >> extra)) {
        throw std::runtime_error("Corrupted save file header");
    }

    FileValidator::validateHeader(signature, version);

    std::ostringstream bodyStream;
    bodyStream << in.rdbuf();
    std::string body = bodyStream.str();

    FileValidator::validateChecksum(body, expectedCrc);
    return GameMemento::deserializeBody(body, version, expectedCrc);
}