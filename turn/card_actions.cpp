#include "card_actions.h"

#include "record_placement_score.h"

#include <algorithm>
#include <utility>

namespace codex {

std::array<int, 4> missingGoldResources(const PlayableCard& card, CardSide side,
                                       const SymbolCounts& counts) {
    std::array<int, 4> missing{};
    const auto* gold = std::get_if<GoldCardRecord>(&card);
    if (gold && side == CardSide::Front) {
        constexpr auto firstResource = static_cast<std::size_t>(CornerContent::Plant);
        const auto& required = gold->card.getFrontConditions();
        for (std::size_t index = 0; index < required.size(); ++index) {
            missing[index] = std::max(0, required[index] - counts[firstResource + index]);
        }
    }
    return missing;
}

bool takeDrawCandidate(Hand& hand, DrawCandidates& candidates, std::size_t index) {
    if (hand.size() >= maxHandSize || index >= candidates.size() || !candidates[index]) {
        return false;
    }
    auto& slot = candidates[index];
    hand.push_back(std::move(*slot));
    slot.reset();
    return true;
}

int applyCardPlacement(Board& board, const PlayableCard& card, CardSide side, BoardPosition position,
                       const std::vector<CoveredCorner>& coveredCorners, PlacementScoring scoring) {
    auto boardCard = std::visit([](const auto& value) -> BoardCard { return value; }, card);
    board.push_back({std::move(boardCard), position, side});
    for (const auto& covered : coveredCorners) {
        board[covered.cardIndex].covered[static_cast<std::size_t>(covered.corner)] = true;
    }
    int points = 0;
    recordPlacementScore(points, board, board.back(), coveredCorners, scoring);
    return points;
}

int placeHandCard(PlayerTurnState& player, std::size_t index, CardSide side, BoardPosition position,
                  const std::vector<CoveredCorner>& coveredCorners, PlacementScoring scoring) {
    const int points = applyCardPlacement(player.board, player.hand[index], side, position, coveredCorners, scoring);
    player.hand.erase(player.hand.begin() + static_cast<std::ptrdiff_t>(index));
    player.score += points;
    return points;
}

} // namespace codex
