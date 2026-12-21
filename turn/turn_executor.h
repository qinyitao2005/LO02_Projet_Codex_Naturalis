#ifndef CODEX_TURN_EXECUTOR_H
#define CODEX_TURN_EXECUTOR_H

#include "game/player_agent.h"

#include <cstddef>
#include <iosfwd>

namespace codex {

// Asks the agent for an action and validates the entire action before applying it.
[[nodiscard]] TurnResult executeTurn(GameState& game, std::size_t seat, PlayerAgent& agent,
                                     std::ostream& output);

} // namespace codex

#endif
