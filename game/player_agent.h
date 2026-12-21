#ifndef CODEX_PLAYER_AGENT_H
#define CODEX_PLAYER_AGENT_H

#include "turn/turn_state.h"

#include <cstddef>
#include <optional>

namespace codex {

struct GameState;

enum class TurnResult { Played, NoCardAvailable, NoLegalPlacement, InputClosed, InvalidAction };

// The optional draw happens before placement, so handIndex refers to the hand after the draw.
struct TurnAction {
    std::optional<std::size_t> drawSlot;
    std::size_t handIndex = 0;
    CardSide side = CardSide::Front;
    BoardPosition position{0, 0};
};

struct AgentDecision {
    TurnResult result = TurnResult::Played;
    TurnAction action{};

    [[nodiscard]] static AgentDecision play(TurnAction chosenAction) {
        return {TurnResult::Played, chosenAction};
    }
    [[nodiscard]] static AgentDecision stop(TurnResult result) {
        return {result, {}};
    }
};

// Agents choose an action without mutating the game state.
class PlayerAgent {
public:
    virtual ~PlayerAgent() = default;

    [[nodiscard]] virtual AgentDecision decide(const GameState& state, std::size_t seat) = 0;
};

} // namespace codex

#endif
