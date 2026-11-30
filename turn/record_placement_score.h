#ifndef CODEX_RECORD_PLACEMENT_SCORE_H
#define CODEX_RECORD_PLACEMENT_SCORE_H

#include "turn_state.h"

namespace codex {

void recordPlacementScore(int& totalScore, const Board& board, const PlacedCard& placedCard,
                          const std::vector<CoveredCorner>& coveredCorners);

} // namespace codex

#endif
