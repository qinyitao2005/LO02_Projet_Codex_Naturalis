#include "check_placement.h"

#include <utility>

namespace codex {

PlacementCheck checkPlacement(const Board& board, BoardPosition position) {
    std::vector<CoveredCorner> coveredCorners;
    bool blockedCorner = false;
    for (std::size_t index = 0; index < board.size(); ++index) {
        const auto& card = board[index];
        const int dx = position.x - card.position.x;
        const int dy = position.y - card.position.y;
        if (dx < -1 || dx > 1 || dy < -1 || dy > 1) {
            continue;
        }
        if (dx == 0 || dy == 0) {
            return {};
        }

        const auto corners = card.corners();
        for (std::size_t corner = 0; corner < cornerOffsets.size(); ++corner) {
            if (cornerOffsets[corner].x == dx && cornerOffsets[corner].y == dy) {
                if (card.covered[corner] || corners[corner] == CornerContent::Dead) {
                    blockedCorner = true;
                } else {
                    coveredCorners.push_back({index, static_cast<CardCorner>(corner)});
                }
                break;
            }
        }
    }

    if (blockedCorner) {
        return {PlacementStatus::BlockedCorner, {}};
    }
    if (coveredCorners.empty()) {
        return {};
    }
    return {PlacementStatus::Legal, std::move(coveredCorners)};
}

} // namespace codex
