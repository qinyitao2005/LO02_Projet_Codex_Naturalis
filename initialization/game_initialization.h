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

enum class PlayerControl { Human, Computer };

struct InitializedPlayer {
    std::string name;
    ObjectiveCard secretObjective;
    PlayerTurnState turn;
    PlayerControl control = PlayerControl::Human;
};

struct GameState {
    GameMode mode;
    std::vector<InitializedPlayer> players;
    std::array<ObjectiveCard, 2> commonObjectives;
    CardDecks decks;
    DrawCandidates drawCandidates{};
    int finalRoundScore = defaultFinalRoundScore;
};

[[nodiscard]] std::optional<GameState> initializeGame(const GameSetup& setup, CardDecks decks,
                                                     std::mt19937& rng, std::istream& input,
                                                     std::ostream& output);

void refillDrawCandidates(GameState& game);

} // namespace codex

#endif
