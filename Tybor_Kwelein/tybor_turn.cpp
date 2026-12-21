#include "tybor_turn.h"

#include "game/game_state.h"
#include "turn/card_actions.h"
#include "turn/check_placement.h"
#include "turn/scan_legal_positions.h"

#include <algorithm>
#include <array>
#include <numeric>
#include <optional>
#include <tuple>
#include <vector>

namespace codex::tybor {
namespace {

struct LegalPlacement {
    BoardPosition position;
    std::vector<CoveredCorner> coveredCorners;
};

struct Move {
    std::size_t cardIndex;
    CardSide side;
    std::size_t placementIndex;
    std::tuple<int, int, std::size_t> merit;
};

std::vector<LegalPlacement> legalPlacements(const Board& board) {
    const auto options = scanLegalPositions(board);
    std::vector<LegalPlacement> placements;
    placements.reserve(options.legal.size());
    for (const auto position : options.legal) {
        placements.push_back({position, checkPlacement(board, position).coveredCorners});
    }
    return placements;
}

void considerCard(const Board& board, const SymbolCounts& counts,
                  const std::vector<LegalPlacement>& placements, const PlayableCard& card,
                  std::size_t cardIndex, PlacementScoring scoring, std::optional<Move>& best) {
    constexpr std::array sides{CardSide::Front, CardSide::Back};
    constexpr auto firstResource = static_cast<std::size_t>(CornerContent::Plant);
    constexpr auto firstItem = static_cast<std::size_t>(CornerContent::Quill);
    for (const auto side : sides) {
        const auto missing = missingGoldResources(card, side, counts);
        if (std::any_of(missing.begin(), missing.end(), [](int count) { return count > 0; })) {
            continue;
        }
        for (std::size_t index = 0; index < placements.size(); ++index) {
            const auto& placement = placements[index];
            auto trialBoard = board;
            const int points = applyCardPlacement(trialBoard, card, side, placement.position,
                                                  placement.coveredCorners, scoring);
            const auto visible = countVisibleSymbols(trialBoard);
            const int resources = std::accumulate(visible.begin() + firstResource,
                                                  visible.begin() + firstItem, 0);
            const auto legalCount = scanLegalPositions(trialBoard).legal.size();
            const auto merit = std::tuple{points, resources, legalCount};
            if (!best || merit > best->merit) {
                best = Move{cardIndex, side, index, merit};
            }
        }
    }
}

} // namespace

AgentDecision TyborAgent::decide(const GameState& state, std::size_t seat) {
    const auto& seatedPlayer = state.players.at(seat);
    const auto& player = seatedPlayer.turn;
    const auto placements = legalPlacements(player.board);
    if (placements.empty()) {
        return AgentDecision::stop(TurnResult::NoLegalPlacement);
    }

    const PlacementScoring scoring = state.mode == GameMode::Solo && seatedPlayer.control == PlayerControl::Computer
        ? PlacementScoring::TyborSolo
        : PlacementScoring::Standard;
    const auto counts = countVisibleSymbols(player.board);
    std::optional<Move> bestHandMove;
    for (std::size_t index = 0; index < player.hand.size(); ++index) {
        considerCard(player.board, counts, placements, player.hand[index], index, scoring, bestHandMove);
    }

    std::optional<Move> bestDraw;
    if (player.hand.size() < maxHandSize) {
        for (std::size_t index = 0; index < state.drawCandidates.size(); ++index) {
            if (state.drawCandidates[index]) {
                considerCard(player.board, counts, placements, *state.drawCandidates[index],
                             index, scoring, bestDraw);
            }
        }
    }

    if (bestDraw) {
        // Take the best public card when there is room, but play it only if it beats the best hand move.
        if (!bestHandMove || bestDraw->merit > bestHandMove->merit) {
            const auto& placement = placements[bestDraw->placementIndex];
            return AgentDecision::play(TurnAction{bestDraw->cardIndex, player.hand.size(),
                                                  bestDraw->side, placement.position});
        }
        const auto& placement = placements[bestHandMove->placementIndex];
        return AgentDecision::play(TurnAction{bestDraw->cardIndex, bestHandMove->cardIndex,
                                              bestHandMove->side, placement.position});
    }
    if (bestHandMove) {
        const auto& placement = placements[bestHandMove->placementIndex];
        return AgentDecision::play(TurnAction{std::nullopt, bestHandMove->cardIndex,
                                              bestHandMove->side, placement.position});
    }
    return AgentDecision::stop(TurnResult::NoCardAvailable);
}

} // namespace codex::tybor
