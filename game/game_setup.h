#ifndef CODEX_GAME_SETUP_H
#define CODEX_GAME_SETUP_H

#include "game_constants.h"

#include <string>
#include <vector>

namespace codex {

enum class GameMode { Solo, Multiplayer };

struct GameSetup {
    GameMode mode;
    std::vector<std::string> playerNames;
    int finalRoundScore = defaultFinalRoundScore;
};

} // namespace codex

#endif
