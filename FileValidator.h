#pragma once

#include <cstdint>
#include <istream>
#include <string>

class FileValidator {
public:
    static bool validate(const std::string& filename);
    static bool validateSignature(std::istream& is);
    static bool validateVersion(std::istream& is);
    static bool validateChecksum(std::istream& is);

    static uint32_t crc32(const std::string& data);
    static void validateHeader(const std::string& signature, uint32_t version);
    static void validateChecksum(const std::string& body, uint32_t expectedCrc);
};