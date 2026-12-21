#ifndef CODEX_RECORD_PLACEMENT_SCORE_H
#define CODEX_RECORD_PLACEMENT_SCORE_H

#include "turn_state.h"

namespace codex {

// The board already contains placedCard and has its covered corners marked.
void recordPlacementScore(int& totalScore, const Board& board, const PlacedCard& placedCard,
                          const std::vector<CoveredCorner>& coveredCorners,
                          PlacementScoring scoring = PlacementScoring::Standard);

} // namespace codex

#endif
