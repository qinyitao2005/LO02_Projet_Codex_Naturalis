#ifndef CODEX_PLAYER_TURN_H
#define CODEX_PLAYER_TURN_H

#include "turn_state.h"

#include <iosfwd>

namespace codex {

enum class TurnResult { Played, NoCardAvailable, NoLegalPlacement, InputClosed };

[[nodiscard]] TurnResult playPlayerTurn(PlayerTurnState& player, DrawCandidates& candidates,
                                        std::istream& input, std::ostream& output);

} // namespace codex

#endif
