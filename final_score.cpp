#include "final_score.h"

#include <ostream>

namespace codex {

std::optional<FinalScoreResult> calculateFinalScore(const GameState&) {
    return std::nullopt;
}

void announceWinner(const FinalScoreResult& result, std::ostream& output) {
    for (const auto& player : result) {
        output << player.name << " scored " << player.total << u8". 总分 " << player.total << u8" 分。\n";
    }
    for (const auto& player : result) {
        if (player.isWinner) {
            output << "Winner " << player.name << u8". 获胜者是 " << player.name << u8"。\n";
        }
    }
}

} // namespace codex
