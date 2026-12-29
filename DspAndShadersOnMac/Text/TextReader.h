//
// Created by Erik Jourgensen on 12/28/26.
//

#ifndef DSPANDSHADERS_TEXTREADER_H
#define DSPANDSHADERS_TEXTREADER_H
#include <string>
#include <filesystem>
#include <fstream>
#include <optional>

struct BinaryReader {
    std::istream& stream;

    [[nodiscard]] std::optional<uint8_t> ReadU8() const {
        uint8_t b = 0;
        if (!stream.read(reinterpret_cast<char*>(&b), 1)) return std::nullopt;
        return b;
    }

    [[nodiscard]] std::optional<uint16_t> ReadU16BE() const {
        uint8_t b[2];
        if (!stream.read(reinterpret_cast<char*>(b), 2)) return std::nullopt;
        return static_cast<uint16_t>((static_cast<uint16_t>(b[0]) << 8) | b[1]);
    }

    [[nodiscard]] std::optional<int16_t> ReadI16BE() const {
        auto v = ReadU16BE();
        return v ? static_cast<int16_t>(*v) : std::optional<int16_t>{};
    }

    [[nodiscard]] std::optional<uint32_t> ReadU32BE() const {
        uint8_t b[4];
        if (!stream.read(reinterpret_cast<char*>(b), 4)) return std::nullopt;
        return (static_cast<uint32_t>(b[0]) << 24) |
               (static_cast<uint32_t>(b[1]) << 16) |
               (static_cast<uint32_t>(b[2]) << 8)  |
               static_cast<uint32_t>(b[3]);
    }

    [[nodiscard]] bool Seek(const std::streamoff offset) const {
        stream.clear(); // clear EOF before seeking backward/forward if needed
        return static_cast<bool>(stream.seekg(offset, std::ios::beg));
    }

    bool Skip(const std::streamoff bytes) const {
        stream.clear(); // clear EOF/fail flags if a prior read hit EOF
        return static_cast<bool>(stream.seekg(bytes, std::ios::cur));
    }
};

inline void ParseFont(const std::string& fontPath) {
    std::ifstream stream(fontPath, std::ios::binary);
    if (!stream.is_open()) return;

    BinaryReader reader{stream};

    auto sfntVersion = reader.ReadU32BE();
    auto numTables   = reader.ReadU16BE();
    if (!sfntVersion || !numTables) return;

    // Skip searchRange (2) + entrySelector (2) = 4 bytes, or all 6 bytes through rangeShift
    if (!reader.Skip(4)) return;
    auto rangeShift = reader.ReadU16BE();

    (void)sfntVersion;
    (void)numTables;
    (void)rangeShift;

    std::printf("numTables: %u\n", static_cast<unsigned>(*numTables));

    for (uint32_t i = 0; i < numTables; ++i) {
        // std::string tag = reader.ReadTag();

    }

}

#endif //DSPANDSHADERS_TEXTREADER_H