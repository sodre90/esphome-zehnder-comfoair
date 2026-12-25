#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace zehnder_comfoair_q
{
    struct UnitInfo
    {
        std::string serial_number;
        std::string firmware_version;
        std::string model;
    };

    // Same encoding as version_decode() in aiocomfoconnect.
    inline std::string decode_unit_version(uint32_t version)
    {
        static const char RELEASE_TYPES[] = {'U', 'D', 'P', 'R'};
        return std::string(1, RELEASE_TYPES[version >> 30]) + std::to_string((version >> 20) & 0x3ff) + "." +
               std::to_string((version >> 10) & 0x3ff) + "." + std::to_string(version & 0x3ff);
    }

    // Reply to a multi-get of NODE properties 0x04, 0x06 and 0x08: a NUL-terminated string, a little-endian
    // UINT32 and a NUL-terminated string. Replies are not matched to requests by sequence number, so
    // anything that does not fit this layout exactly is another command's reply.
    inline std::optional<UnitInfo> parse_unit_info(const std::vector<uint8_t> &data)
    {
        static const size_t VERSION_LENGTH = 4;

        const auto serial_end = std::find(data.begin(), data.end(), 0);
        if (serial_end == data.begin() || data.end() - serial_end <= std::ptrdiff_t(1 + VERSION_LENGTH))
            return std::nullopt;

        const auto version_begin = serial_end + 1;
        const auto model_begin = version_begin + VERSION_LENGTH;
        const auto model_end = std::find(model_begin, data.end(), 0);
        if (model_end == model_begin || model_end == data.end() || model_end + 1 != data.end())
            return std::nullopt;

        uint32_t version = 0;
        for (size_t i = 0; i < VERSION_LENGTH; i++)
            version |= uint32_t(version_begin[i]) << (8 * i);

        return UnitInfo{std::string(data.begin(), serial_end), decode_unit_version(version),
                        std::string(model_begin, model_end)};
    }
}
