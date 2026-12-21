#ifndef CODEX_AGENT_FACTORY_H
#define CODEX_AGENT_FACTORY_H

#include "game/player_agent.h"

#include <iosfwd>
#include <memory>
#include <vector>

namespace codex {

// Creates a human or Tybor agent for each seat, in seat order.
[[nodiscard]] std::vector<std::unique_ptr<PlayerAgent>> makeDefaultAgents(
    const GameState& game, std::istream& input, std::ostream& output);

} // namespace codex

#endif
