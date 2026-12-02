#ifndef CODEX_OBJECTIVE_SCORE_H
#define CODEX_OBJECTIVE_SCORE_H

#include "turn/turn_state.h"

namespace codex {

[[nodiscard]] int calculateObjectiveScore(const Board& board, const ObjectiveCard& objective);

} // namespace codex

#endif
