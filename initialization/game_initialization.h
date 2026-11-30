#ifndef CODEX_GAME_INITIALIZATION_H
#define CODEX_GAME_INITIALIZATION_H

#include "cards/card_generator.h"
#include "game_start.h"
#include "turn/turn_state.h"

#include <array>
#include <iosfwd>
#include <optional>
#include <random>
#include <string>
#include <vector>

namespace codex {

struct InitializedPlayer {
    std::string name;
    ObjectiveCard secretObjective;
    PlayerTurnState turn;
};

struct GameState {
    GameMode mode;
    std::vector<InitializedPlayer> players;
    std::array<ObjectiveCard, 2> commonObjectives;
    CardDecks decks;
};

[[nodiscard]] std::optional<GameState> initializeGame(const GameSetup& setup, CardDecks decks,
                                                     std::mt19937& rng, std::istream& input,
                                                     std::ostream& output);

} // namespace codex

#endif
