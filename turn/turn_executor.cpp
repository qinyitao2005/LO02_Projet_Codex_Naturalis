#include "turn_executor.h"

#include "board_symbols.h"
#include "card_actions.h"
#include "check_placement.h"
#include "display_board_preview.h"
#include "display/display_playable_card.h"
#include "game/game_state.h"
#include "scan_legal_positions.h"

#include <algorithm>
#include <ostream>

namespace codex {

TurnResult executeTurn(GameState& game, std::size_t seat, PlayerAgent& agent,
                       std::ostream& output) {
    auto& player = game.players.at(seat);
    auto& turn = player.turn;

    const auto options = scanLegalPositions(turn.board);
    if (options.legal.empty()) {
        displayBoardPreview(turn.board, options, output);
        output << player.name << u8" has no legal positions and passes. "
               << player.name << u8" 当前棋盘没有合法落点，跳过本回合。\n";
        return TurnResult::NoLegalPlacement;
    }
    if (turn.hand.empty() && std::none_of(game.drawCandidates.begin(), game.drawCandidates.end(),
                                         [](const auto& slot) { return slot.has_value(); })) {
        output << player.name << u8" has no card to draw or play. "
               << player.name << u8" 无牌可抽也无牌可出，跳过本回合。\n";
        return TurnResult::NoCardAvailable;
    }

    const AgentDecision decision = agent.decide(game, seat);
    if (decision.result != TurnResult::Played) {
        return decision.result;
    }
    const TurnAction& action = decision.action;

    // Validate the whole action before mutating anything.
    if (action.drawSlot &&
        (turn.hand.size() >= maxHandSize || *action.drawSlot >= game.drawCandidates.size() ||
         !game.drawCandidates[*action.drawSlot])) {
        return TurnResult::InvalidAction;
    }
    const std::size_t handSizeAfterDraw = turn.hand.size() + (action.drawSlot ? 1 : 0);
    if (action.handIndex >= handSizeAfterDraw ||
        (action.side != CardSide::Front && action.side != CardSide::Back)) {
        return TurnResult::InvalidAction;
    }
    const bool playsDrawnCard = action.drawSlot && action.handIndex == turn.hand.size();
    const PlayableCard& chosen = playsDrawnCard ? *game.drawCandidates[*action.drawSlot]
                                               : turn.hand[action.handIndex];
    const auto counts = countVisibleSymbols(turn.board);
    const auto missing = missingGoldResources(chosen, action.side, counts);
    if (std::any_of(missing.begin(), missing.end(), [](int count) { return count > 0; })) {
        return TurnResult::InvalidAction;
    }
    // Use the scanned coordinates before passing an arbitrary agent position to board arithmetic.
    if (std::none_of(options.legal.begin(), options.legal.end(), [&action](BoardPosition position) {
            return position.x == action.position.x && position.y == action.position.y;
        })) {
        return TurnResult::InvalidAction;
    }
    const auto check = checkPlacement(turn.board, action.position);

    const PlayableCard playedCard = chosen;
    if (action.drawSlot && !takeDrawCandidate(turn.hand, game.drawCandidates, *action.drawSlot)) {
        return TurnResult::InvalidAction;
    }
    const PlacementScoring scoring = game.mode == GameMode::Solo && player.control == PlayerControl::Computer
        ? PlacementScoring::TyborSolo
        : PlacementScoring::Standard;
    const int points = placeHandCard(turn, action.handIndex, action.side, action.position,
                                     check.coveredCorners, scoring);

    if (action.drawSlot) {
        output << player.name << " draws from public slot " << (*action.drawSlot + 1) << ". "
               << player.name << u8" 从公共牌区抽取第 " << (*action.drawSlot + 1) << u8" 张牌。\n";
    }
    output << player.name << " plays at (" << action.position.x << ", " << action.position.y << ") | "
           << display::playableTypeName(playedCard) << " | "
           << (action.side == CardSide::Front ? u8"Front 正面" : u8"Back 背面") << '\n';
    display::printPlayedCard(playedCard, action.side, output);
    output << player.name << " scores " << points << " | Total " << turn.score << ". "
           << player.name << u8" 本次得 " << points << u8" 分，累计 " << turn.score << u8" 分。\n";
    return TurnResult::Played;
}

} // namespace codex
