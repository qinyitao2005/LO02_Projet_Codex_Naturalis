#include "tybor_turn.h"

#include "display/display_playable_card.h"
#include "turn/card_actions.h"
#include "turn/scan_legal_positions.h"

#include <algorithm>
#include <array>
#include <numeric>
#include <ostream>
#include <tuple>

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
                  std::size_t cardIndex, std::optional<Move>& best) {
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
                                                   placement.coveredCorners);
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

TurnResult playTurn(PlayerTurnState& player, DrawCandidates& candidates, std::ostream& output) {
    const auto placements = legalPlacements(player.board);
    if (placements.empty()) {
        output << u8"Tybor has no legal positions. Tybor 没有合法落点。\n";
        return TurnResult::NoLegalPlacement;
    }

    const auto counts = countVisibleSymbols(player.board);
    std::optional<Move> bestMove;
    for (std::size_t index = 0; index < player.hand.size(); ++index) {
        considerCard(player.board, counts, placements, player.hand[index], index, bestMove);
    }

    if (player.hand.size() < maxHandSize) {
        std::optional<Move> bestDraw;
        for (std::size_t index = 0; index < candidates.size(); ++index) {
            if (candidates[index]) {
                considerCard(player.board, counts, placements, *candidates[index], index, bestDraw);
            }
        }
        if (bestDraw && takeDrawCandidate(player.hand, candidates, bestDraw->cardIndex)) {
            const auto slot = bestDraw->cardIndex + 1;
            output << "Tybor draws from public slot " << slot << u8". Tybor 从公共牌区抽取第 "
                   << slot << u8" 张牌。\n";
            if (!bestMove || bestDraw->merit > bestMove->merit) {
                bestDraw->cardIndex = player.hand.size() - 1;
                bestMove = bestDraw;
            }
        }
    }

    if (!bestMove) {
        output << u8"Tybor has no card to play. Tybor 没有可打出的牌。\n";
        return TurnResult::NoCardAvailable;
    }

    const auto& move = *bestMove;
    const auto& placement = placements[move.placementIndex];
    const auto& card = player.hand[move.cardIndex];
    const auto [x, y] = placement.position;
    output << "Tybor plays at (" << x << ", " << y << u8"). Tybor 落牌坐标为 (" << x << ", " << y
           << u8")。 | " << display::playableTypeName(card) << '\n';
    display::printPlayedCard(card, move.side, output);
    const int points = placeHandCard(player, move.cardIndex, move.side, placement.position,
                                     placement.coveredCorners);
    output << "Tybor scores " << points << " | Total " << player.score << u8". Tybor 本次得 "
           << points << u8" 分，累计 " << player.score << u8" 分。\n";
    return TurnResult::Played;
}

} // namespace codex::tybor
