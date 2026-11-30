#ifndef CODEX_CHECK_PLACEMENT_H
#define CODEX_CHECK_PLACEMENT_H

#include "turn_state.h"

namespace codex {

struct PlacementCheck {
    bool legal = false;
    std::vector<CoveredCorner> coveredCorners;
};

[[nodiscard]] PlacementCheck checkPlacement(const Board& board, const PlayableCard& card,
                                             CardSide side, BoardPosition position);

} // namespace codex

#endif
