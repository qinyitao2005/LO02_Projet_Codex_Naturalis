#ifndef CODEX_GAME_STATE_H
#define CODEX_GAME_STATE_H

#include "game_setup.h"
#include "turn/turn_state.h"

#include <array>
#include <optional>
#include <string>
#include <vector>

namespace codex {

enum class PlayerControl { Human, Computer };

struct InitializedPlayer {
    std::string name;
    std::optional<ObjectiveCard> secretObjective;
    PlayerTurnState turn;
    PlayerControl control = PlayerControl::Human;
};

struct GameState {
    GameMode mode;
    std::vector<InitializedPlayer> players;
    std::array<ObjectiveCard, commonObjectiveCount> commonObjectives;
    CardDecks decks;
    DrawCandidates drawCandidates{};
    int finalRoundScore = defaultFinalRoundScore;
};

} // namespace codex

#endif
