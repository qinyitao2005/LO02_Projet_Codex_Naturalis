#ifndef CODEX_GAME_START_H
#define CODEX_GAME_START_H

#include <iosfwd>
#include <optional>
#include <string>
#include <vector>

namespace codex {

// Set after startup has collected all human player names.
extern int playerCount;

enum class GameMode { Solo, Multiplayer };

inline constexpr int defaultFinalRoundScore = 10;

struct GameSetup {
    GameMode mode;
    std::vector<std::string> playerNames;
    int finalRoundScore = defaultFinalRoundScore;
};

[[nodiscard]] std::optional<GameSetup> readGameSetup(std::istream& input, std::ostream& output);

} // namespace codex

#endif
