#ifndef CODEX_DISPLAY_BOARD_PREVIEW_H
#define CODEX_DISPLAY_BOARD_PREVIEW_H

#include "scan_legal_positions.h"

#include <iosfwd>

namespace codex {

// The position labels start at 1 and follow options.legal in order.
void displayBoardPreview(const Board& board, const PlacementOptions& options, std::ostream& output);

} // namespace codex

#endif
