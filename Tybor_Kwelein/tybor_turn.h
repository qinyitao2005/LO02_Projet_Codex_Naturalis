#ifndef CODEX_TYBOR_TURN_H
#define CODEX_TYBOR_TURN_H

#include "game/player_agent.h"

namespace codex::tybor {

inline constexpr char name[] = "Tybor Kwelein";
inline constexpr auto startingSide = CardSide::Back;

class TyborAgent final : public PlayerAgent {
public:
    [[nodiscard]] AgentDecision decide(const GameState& state, std::size_t seat) override;
};

} // namespace codex::tybor

#endif
