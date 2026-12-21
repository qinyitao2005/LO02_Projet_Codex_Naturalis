#ifndef CODEX_PLAYER_TURN_H
#define CODEX_PLAYER_TURN_H

#include "game/player_agent.h"

#include <iosfwd>

namespace codex {

// Interactive policy that renders prompts and returns a decision without applying it.
class HumanAgent final : public PlayerAgent {
public:
    HumanAgent(std::istream& input, std::ostream& output);

    [[nodiscard]] AgentDecision decide(const GameState& state, std::size_t seat) override;

private:
    std::istream& input_;
    std::ostream& output_;
};

} // namespace codex

#endif
