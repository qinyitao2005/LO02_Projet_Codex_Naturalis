#ifndef CODEX_SCAN_LEGAL_POSITIONS_H
#define CODEX_SCAN_LEGAL_POSITIONS_H

#include "turn_state.h"

namespace codex {

[[nodiscard]] std::vector<BoardPosition> scanLegalPositions(const Board& board,
                                                            const PlayableCard& card,
                                                            CardSide side);

} // namespace codex

#endif
