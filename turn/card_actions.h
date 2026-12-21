#ifndef CODEX_CARD_ACTIONS_H
#define CODEX_CARD_ACTIONS_H

#include "board_symbols.h"
#include "check_placement.h"

namespace codex {

[[nodiscard]] std::array<int, 4> missingGoldResources(const PlayableCard& card, CardSide side,
                                                       const SymbolCounts& counts);
[[nodiscard]] bool takeDrawCandidate(Hand& hand, DrawCandidates& candidates, std::size_t index);

// The caller checks the required resources and the position before applying a placement.
int applyCardPlacement(Board& board, const PlayableCard& card, CardSide side, BoardPosition position,
                       const std::vector<CoveredCorner>& coveredCorners,
                       PlacementScoring scoring = PlacementScoring::Standard);
int placeHandCard(PlayerTurnState& player, std::size_t index, CardSide side, BoardPosition position,
                  const std::vector<CoveredCorner>& coveredCorners,
                  PlacementScoring scoring = PlacementScoring::Standard);

} // namespace codex

#endif
