#pragma once
#include <windows.h>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <random>
#include <string>
#include <vector>

namespace recording {
struct History {
    uint32_t seed = std::random_device{}();
    std::vector<std::string> lines;
    size_t position = 0;

    void submit(const std::string& line) {
        lines.resize(position);
        lines.push_back(line);
        ++position;
    }

    static constexpr auto file = "codex-recording.sav";
    static constexpr auto temp = "codex-recording.sav.tmp";
    static constexpr size_t limit = 16 * 1024 * 1024;

    static uint32_t checksum(const std::string& data) {
        uint32_t hash = 2166136261u;
        for (unsigned char c : data) hash = (hash ^ c) * 16777619u;
        return hash;
    }

    bool save() const {
        if (lines.size() > 100000) return false;
        std::string data = "CNR1";
        auto put = [&](uint32_t n) { data.append(reinterpret_cast<const char*>(&n), 4); };
        put(seed);
        put(static_cast<uint32_t>(position));
        put(static_cast<uint32_t>(lines.size()));
        for (const auto& line : lines) {
            if (line.size() > limit || data.size() + line.size() + 8 > limit) return false;
            put(static_cast<uint32_t>(line.size()));
            data += line;
        }
        put(checksum(data));
        std::ofstream out(temp, std::ios::binary);
        out.write(data.data(), data.size());
        out.close();
        return out && MoveFileExA(temp, file, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
    }

    bool load() {
        std::ifstream in(file, std::ios::binary | std::ios::ate);
        const std::streamoff size = in.tellg();
        if (size < 20 || size > static_cast<std::streamoff>(limit)) return false;
        std::string data(size, '\0');
        in.seekg(0);
        if (!in.read(data.data(), size) || data.compare(0, 4, "CNR1")) return false;
        auto get = [&](size_t offset) {
            uint32_t n;
            std::memcpy(&n, data.data() + offset, 4);
            return n;
        };
        const auto expected = get(data.size() - 4);
        data.resize(data.size() - 4);
        const auto count = get(12);
        if (checksum(data) != expected || count > 100000 || get(8) > count) return false;
        std::vector<std::string> parsed;
        size_t offset = 16;
        for (uint32_t i = 0; i < count; ++i) {
            if (offset + 4 > data.size()) return false;
            const auto len = get(offset);
            offset += 4;
            if (len > data.size() - offset) return false;
            parsed.emplace_back(data, offset, len);
            offset += len;
        }
        if (offset != data.size()) return false;
        seed = get(4);
        position = get(8);
        lines.swap(parsed);
        return true;
    }
};
}
