#include "final_score.h"

#include "initialization/game_initialization.h"
#include "objective_score.h"

#include <algorithm>
#include <ostream>
#include <utility>

namespace codex {

std::optional<FinalScoreResult> calculateFinalScore(const GameState& game) {
    if (game.players.empty()) {
        return std::nullopt;
    }

    FinalScoreResult result;
    result.reserve(game.players.size());
    for (const auto& player : game.players) {
        const auto& board = player.turn.board;
        const int placementPoints = player.turn.score;
        int objectivePoints = calculateObjectiveScore(board, player.secretObjective);
        for (const auto& objective : game.commonObjectives) {
            objectivePoints += calculateObjectiveScore(board, objective);
        }
        result.push_back({player.name, placementPoints + objectivePoints, false,
                          placementPoints, objectivePoints});
    }

    const auto rank = [](const PlayerFinalScore& score) {
        return std::pair{score.total, score.objectivePoints};
    };
    const auto best = std::max_element(result.begin(), result.end(), [&](const auto& first, const auto& second) {
        return rank(first) < rank(second);
    });
    const auto winningRank = rank(*best);
    for (auto& player : result) {
        player.isWinner = rank(player) == winningRank;
    }
    return result;
}

void announceWinner(const FinalScoreResult& result, std::ostream& output) {
    std::size_t seat = 1;
    for (const auto& player : result) {
        output << "Player " << seat << u8" 玩家" << seat << u8"：" << player.name << u8"："
               << player.placementPoints << " + " << player.objectivePoints << " = " << player.total << '\n';
        ++seat;
    }

    const auto winnerCount = std::count_if(result.begin(), result.end(),
                                          [](const auto& player) { return player.isWinner; });
    if (winnerCount == 0) {
        return;
    }
    output << (winnerCount == 1 ? u8"Winner 获胜者：" : u8"Joint winners 并列获胜者：");
    bool firstWinner = true;
    for (const auto& player : result) {
        if (player.isWinner) {
            if (!firstWinner) {
                output << u8"、";
            }
            output << player.name;
            firstWinner = false;
        }
    }
    output << '\n';
}

} // namespace codex
