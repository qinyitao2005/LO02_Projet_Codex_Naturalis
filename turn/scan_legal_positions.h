#ifndef CODEX_SCAN_LEGAL_POSITIONS_H
#define CODEX_SCAN_LEGAL_POSITIONS_H

#include "turn_state.h"

namespace codex {

struct PlacementOptions {
    std::vector<BoardPosition> legal;
    std::vector<BoardPosition> blocked;
};

[[nodiscard]] PlacementOptions scanLegalPositions(const Board& board);

} // namespace codex

#endif
