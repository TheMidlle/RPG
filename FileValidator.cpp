#include "FileValidator.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include "GameMemento.h"

uint32_t FileValidator::crc32(const std::string& data) {
    uint32_t crc = 0xFFFFFFFFu;
    for (unsigned char c : data) {
        crc ^= c;
        for (int i = 0; i < 8; ++i) {
            uint32_t mask = (crc & 1u) ? 0xFFFFFFFFu : 0u;
            crc = (crc >> 1) ^ (0xEDB88320u & mask);
        }
    }
    return ~crc;
}

bool FileValidator::validateSignature(std::istream& is) {
    std::string signature;
    if (!(is >> signature)) {
        return false;
    }
    return signature == GameMemento::SIGNATURE;
}

bool FileValidator::validateVersion(std::istream& is) {
    uint32_t version = 0;
    if (!(is >> version)) {
        return false;
    }
    return version == GameMemento::VERSION;
}

bool FileValidator::validateChecksum(std::istream& is) {
    uint32_t expectedCrc = 0;
    if (!(is >> expectedCrc)) {
        return false;
    }
    std::string trailing;
    std::getline(is, trailing);
    if (trailing.find_first_not_of(" \t\r") != std::string::npos) {
        return false;
    }
    std::ostringstream bodyStream;
    bodyStream << is.rdbuf();
    return crc32(bodyStream.str()) == expectedCrc;
}

bool FileValidator::validate(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in.is_open()) {
        return false;
    }
    return validateSignature(in) && validateVersion(in) && validateChecksum(in);
}

void FileValidator::validateHeader(const std::string& signature, uint32_t version) {
    if (signature != GameMemento::SIGNATURE) {
        throw std::runtime_error("Invalid save file signature");
    }
    if (version != GameMemento::VERSION) {
        throw std::runtime_error("Unsupported save file version");
    }
}

void FileValidator::validateChecksum(const std::string& body, uint32_t expectedCrc) {
    uint32_t actualCrc = crc32(body);
    if (actualCrc != expectedCrc) {
        throw std::runtime_error("Save file checksum mismatch");
    }
}