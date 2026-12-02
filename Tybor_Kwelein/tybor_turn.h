#ifndef CODEX_TYBOR_TURN_H
#define CODEX_TYBOR_TURN_H

#include "turn/player_turn.h"

namespace codex::tybor {

inline constexpr char name[] = "Tybor Kwelein";
inline constexpr auto startingSide = CardSide::Back;

[[nodiscard]] TurnResult playTurn(PlayerTurnState& player, DrawCandidates& candidates,
                                  std::ostream& output);

} // namespace codex::tybor

#endif
