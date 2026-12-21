#include "record_placement_score.h"
#include "board_symbols.h"

namespace codex {

void recordPlacementScore(int& totalScore, const Board& board, const PlacedCard& placedCard,
                          const std::vector<CoveredCorner>& coveredCorners, PlacementScoring scoring) {
    if (placedCard.side == CardSide::Back) {
        return;
    }

    const auto* gold = std::get_if<GoldCardRecord>(&placedCard.card);
    if (scoring == PlacementScoring::TyborSolo) {
        if (gold) {
            totalScore += gold->card.getFrontPoints();
        }
        return;
    }

    if (const auto* resource = std::get_if<ResourceCard>(&placedCard.card)) {
        totalScore += resource->getFrontPoints();
        return;
    }

    if (!gold) {
        return;
    }

    switch (gold->scoringMode) {
    case GoldScoringMode::Fixed:
        totalScore += gold->card.getFrontPoints();
        break;
    case GoldScoringMode::PerItem:
        if (gold->scoringItem) {
            const auto counts = countVisibleSymbols(board);
            totalScore += counts[static_cast<std::size_t>(*gold->scoringItem)]
                          * gold->pointsPerUnit.value_or(0);
        }
        break;
    case GoldScoringMode::PerCoveredCorner:
        totalScore += static_cast<int>(coveredCorners.size()) * gold->pointsPerUnit.value_or(0);
        break;
    }
}

} // namespace codex
