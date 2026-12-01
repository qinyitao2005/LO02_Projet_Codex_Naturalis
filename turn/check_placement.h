#ifndef CODEX_CHECK_PLACEMENT_H
#define CODEX_CHECK_PLACEMENT_H

#include "turn_state.h"

namespace codex {

enum class PlacementStatus { InvalidPosition, BlockedCorner, Legal };

struct PlacementCheck {
    PlacementStatus status = PlacementStatus::InvalidPosition;
    std::vector<CoveredCorner> coveredCorners;
};

[[nodiscard]] PlacementCheck checkPlacement(const Board& board, BoardPosition position);

} // namespace codex

#endif
