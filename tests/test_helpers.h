#ifndef CODEX_TEST_HELPERS_H
#define CODEX_TEST_HELPERS_H

#include "cards/card_generator.h"
#include "game/game_state.h"
#include "game/player_agent.h"
#include "scoring/objective_score.h"
#include "turn/scan_legal_positions.h"
#include "turn/turn_state.h"

#include <array>
#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace test_helpers {

using namespace codex;

inline constexpr std::array<CornerContent, 4> emptyCorners{
    CornerContent::Empty, CornerContent::Empty, CornerContent::Empty, CornerContent::Empty};

inline CardFront cardFront(const std::array<CornerContent, 4>& corners) {
    return CardFront{corners[0], corners[1], corners[2], corners[3]};
}

inline CardBack cardBack(const std::array<CornerContent, 4>& corners, std::vector<Kingdom> center) {
    return CardBack{corners[0], corners[1], corners[2], corners[3], std::move(center)};
}

inline StartingCard startingCard(const std::array<CornerContent, 4>& frontCorners = emptyCorners,
                                 const std::array<CornerContent, 4>& backCorners = emptyCorners,
                                 std::vector<Kingdom> center = {}) {
    return StartingCard(cardFront(frontCorners), cardBack(backCorners, std::move(center)));
}

inline ResourceCard resourceCard(
    int frontPoints, const std::array<CornerContent, 4>& frontCorners = emptyCorners,
    const std::array<CornerContent, 4>& backCorners = emptyCorners,
    std::vector<Kingdom> center = {}) {
    return ResourceCard(cardFront(frontCorners), cardBack(backCorners, std::move(center)),
                        frontPoints);
}

inline GoldCardRecord goldRecord(int printedPoints, std::array<int, 4> conditions,
                                 const std::array<CornerContent, 4>& frontCorners,
                                 GoldScoringMode scoringMode,
                                 std::optional<int> pointsPerUnit = std::nullopt,
                                 std::optional<CornerContent> scoringItem = std::nullopt) {
    return GoldCardRecord{GoldCard(cardFront(frontCorners), CardBack{}, printedPoints, conditions),
                          scoringMode, pointsPerUnit, scoringItem};
}

// A board card whose only relevant property for objective tests is its main kingdom.
inline BoardCard kingdomCard(Kingdom kingdom) {
    return BoardCard{resourceCard(0, emptyCorners, emptyCorners, {kingdom})};
}

inline PlacedCard placed(BoardCard card, BoardPosition position, CardSide side = CardSide::Front) {
    return PlacedCard{std::move(card), position, side, {}};
}

inline ObjectiveCard threeSame(Kingdom kingdom, int points = 2) {
    return ObjectiveCard(points, ThreeSameResources{kingdom});
}

inline ObjectiveCard twoSame(CornerContent item, int points = 2) {
    return ObjectiveCard(points, TwoSameItems{item});
}

inline ObjectiveCard oneEach(int points = 3) {
    return ObjectiveCard(points, OneOfEachItem{});
}

inline ObjectiveCard pattern(int points, std::array<ObjectivePatternPosition, 3> positions) {
    return ObjectiveCard(points, ThreeCardPattern{positions});
}

inline ObjectiveCard zeroObjective() {
    return oneEach(0);
}

inline InitializedPlayer humanPlayer(std::string name, PlayerTurnState turn,
                                     ObjectiveCard secret = zeroObjective()) {
    return InitializedPlayer{std::move(name), std::move(secret), std::move(turn),
                             PlayerControl::Human};
}

inline InitializedPlayer computerPlayer(std::string name, PlayerTurnState turn,
                                       std::optional<ObjectiveCard> secret = std::nullopt) {
    return InitializedPlayer{std::move(name), std::move(secret), std::move(turn),
                             PlayerControl::Computer};
}

inline GameState makeGame(GameMode mode, std::vector<InitializedPlayer> players,
                          int threshold = 20) {
    return GameState{mode, std::move(players), {zeroObjective(), zeroObjective()},
                     CardDecks{}, DrawCandidates{}, threshold};
}

class FixedAgent final : public PlayerAgent {
public:
    explicit FixedAgent(AgentDecision decision) : decision_(std::move(decision)) {}

    AgentDecision decide(const GameState&, std::size_t) override { return decision_; }

private:
    AgentDecision decision_;
};

// Plays the first hand card face up at the first legal position. Used to drive
// the round controller in deterministic end-game tests.
class FrontScoringAgent final : public PlayerAgent {
public:
    std::size_t calls = 0;

    AgentDecision decide(const GameState& state, std::size_t seat) override {
        ++calls;
        const auto& turn = state.players.at(seat).turn;
        if (turn.hand.empty()) {
            return AgentDecision::stop(TurnResult::NoCardAvailable);
        }
        const auto options = scanLegalPositions(turn.board);
        if (options.legal.empty()) {
            return AgentDecision::stop(TurnResult::NoLegalPlacement);
        }
        return AgentDecision::play(
            TurnAction{std::nullopt, 0, CardSide::Front, options.legal.front()});
    }
};

} // namespace test_helpers

#endif
