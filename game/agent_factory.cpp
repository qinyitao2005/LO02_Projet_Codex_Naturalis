#include "agent_factory.h"

#include "Tybor_Kwelein/tybor_turn.h"
#include "game/game_state.h"
#include "turn/player_turn.h"

namespace codex {

std::vector<std::unique_ptr<PlayerAgent>> makeDefaultAgents(
    const GameState& game, std::istream& input, std::ostream& output) {
    std::vector<std::unique_ptr<PlayerAgent>> agents;
    agents.reserve(game.players.size());
    for (const auto& player : game.players) {
        if (player.control == PlayerControl::Computer) {
            agents.push_back(std::make_unique<tybor::TyborAgent>());
        } else {
            agents.push_back(std::make_unique<HumanAgent>(input, output));
        }
    }
    return agents;
}

} // namespace codex
