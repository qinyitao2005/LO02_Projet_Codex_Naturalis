#include "scan_legal_positions.h"
#include "check_placement.h"

#include <set>
#include <utility>

namespace codex {

PlacementOptions scanLegalPositions(const Board& board) {
    // Sort by row first, then column, so the grid and its numeric choices agree.
    std::set<std::pair<int, int>> coordinates;
    for (const auto& card : board) {
        for (const auto offset : cornerOffsets) {
            coordinates.emplace(card.position.y + offset.y, card.position.x + offset.x);
        }
    }

    PlacementOptions options;
    for (const auto& [y, x] : coordinates) {
        const BoardPosition position{x, y};
        const auto status = checkPlacement(board, position).status;
        if (status == PlacementStatus::Legal) {
            options.legal.push_back(position);
        } else if (status == PlacementStatus::BlockedCorner) {
            options.blocked.push_back(position);
        }
    }
    return options;
}

} // namespace codex
