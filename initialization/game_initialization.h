#ifndef CODEX_GAME_INITIALIZATION_H
#define CODEX_GAME_INITIALIZATION_H

#include "game/game_state.h"

#include <iosfwd>
#include <optional>
#include <random>

namespace codex {

[[nodiscard]] std::optional<GameState> initializeGame(const GameSetup& setup, CardDecks decks,
                                                     std::mt19937& rng, std::istream& input,
                                                     std::ostream& output);

void refillDrawCandidates(GameState& game);

} // namespace codex

#endif
