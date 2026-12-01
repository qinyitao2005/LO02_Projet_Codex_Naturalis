#include "game_start.h"

#include <charconv>
#include <cstddef>
#include <istream>
#include <ostream>
#include <string_view>

namespace codex {

int playerCount = 0;

namespace {

std::string_view trimWhitespace(std::string_view value) {
    constexpr std::string_view whitespace = " \t\r\n\v\f";
    const auto first = value.find_first_not_of(whitespace);
    if (first == std::string_view::npos) {
        return {};
    }
    return value.substr(first, value.find_last_not_of(whitespace) - first + 1);
}

std::optional<int> parseWholeNumber(std::string_view number) {
    if (number.empty()) {
        return std::nullopt;
    }
    int value = 0;
    const auto end = number.data() + number.size();
    const auto [parsedEnd, error] = std::from_chars(number.data(), end, value);
    if (error == std::errc{} && parsedEnd == end) {
        return value;
    }
    return std::nullopt;
}

std::optional<int> readPlayerCount(std::istream& input, std::ostream& output) {
    while (true) {
        output << u8"Number of players (1-4): 玩家人数（1-4）： " << std::flush;
        std::string line;
        if (!std::getline(input, line)) {
            return std::nullopt;
        }

        const auto count = parseWholeNumber(trimWhitespace(line));
        if (count && *count >= 1 && *count <= 4) {
            return count;
        }
        output << u8"Enter a whole number from 1 to 4. 请输入 1 到 4 之间的整数。\n";
    }
}

std::optional<int> readFinalRoundScore(std::istream& input, std::ostream& output) {
    while (true) {
        output << "Final-round score (Enter for " << defaultFinalRoundScore
               << u8"): 输入结算门槛（回车默认 " << defaultFinalRoundScore << u8" 分）： " << std::flush;
        std::string line;
        if (!std::getline(input, line)) {
            return std::nullopt;
        }

        const auto number = trimWhitespace(line);
        if (number.empty()) {
            return defaultFinalRoundScore;
        }
        const auto score = parseWholeNumber(number);
        if (score && *score > 0) {
            return score;
        }
        output << u8"Enter a positive whole number. 请输入正整数。\n";
    }
}

} // namespace

std::optional<GameSetup> readGameSetup(std::istream& input, std::ostream& output) {
    output << u8"Welcome to Codex Naturalis. 欢迎来到《Codex Naturalis》。\n"
           << u8"Press Enter to begin. 按 Enter 开始。\n" << std::flush;
    std::string line;
    if (!std::getline(input, line)) {
        return std::nullopt;
    }

    const auto count = readPlayerCount(input, output);
    if (!count) {
        return std::nullopt;
    }

    GameSetup setup{*count == 1 ? GameMode::Solo : GameMode::Multiplayer, {}};
    setup.playerNames.reserve(static_cast<std::size_t>(*count));
    for (int seat = 1; seat <= *count; ++seat) {
        while (true) {
            output << "Name of player " << seat << u8": 第 " << seat << u8" 位玩家的姓名： "
                   << std::flush;
            if (!std::getline(input, line)) {
                return std::nullopt;
            }
            const auto name = trimWhitespace(line);
            if (!name.empty()) {
                setup.playerNames.emplace_back(name);
                break;
            }
            output << u8"Enter a name. 请输入姓名。\n";
        }
    }

    const auto score = readFinalRoundScore(input, output);
    if (!score) {
        return std::nullopt;
    }
    setup.finalRoundScore = *score;
    playerCount = *count;
    return setup;
}

} // namespace codex
