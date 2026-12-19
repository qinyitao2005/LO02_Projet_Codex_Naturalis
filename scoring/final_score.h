#ifndef CODEX_FINAL_SCORE_H
#define CODEX_FINAL_SCORE_H

#include <iosfwd>
#include <optional>
#include <string>
#include <vector>

namespace codex {

struct GameState;

struct PlayerFinalScore {
    std::string name;
    int total;
    bool isWinner = false;
    int placementPoints = 0;
    int objectivePoints = 0;
};

using FinalScoreResult = std::vector<PlayerFinalScore>;

[[nodiscard]] std::optional<FinalScoreResult> calculateFinalScore(const GameState& game);
void announceWinner(const FinalScoreResult& result, std::ostream& output);

} // namespace codex

#endif
