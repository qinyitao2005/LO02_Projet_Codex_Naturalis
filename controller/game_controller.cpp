#include "game_controller.h"

#include "Tybor_Kwelein/tybor_turn.h"
#include "initialization/game_initialization.h"
#include "turn/player_turn.h"

#include <istream>
#include <limits>
#include <ostream>
#include <string>

namespace codex {
namespace {

GameEndReason playRounds(GameState& game, std::istream& input, std::ostream& output,
                         bool passTerminal) {
    const int finalRoundScore = game.finalRoundScore;
    output << "Final-round score " << finalRoundScore << u8" points. 结算门槛 " << finalRoundScore << u8" 分。\n";

    bool hasPreviousTurn = false;
    for (int round = 1; ; ++round) {
        output << "\nRound " << round << u8" | 第 " << round << u8" 轮\n";
        bool lastRound = false;
        bool anyonePlayed = false;

        for (auto& player : game.players) {
            if (passTerminal && hasPreviousTurn) {
                output << "\nPass the terminal to " << player.name << u8". 请把终端交给 " << player.name
                       << u8"。 Press Enter when ready. 准备好后按 Enter。\n" << std::flush;
                std::string line;
                if (!std::getline(input, line)) {
                    return GameEndReason::InputClosed;
                }
            }
            hasPreviousTurn = true;
            const bool computer = player.control == PlayerControl::Computer;
            output << player.name << u8" to play. 轮到 " << player.name << u8"。\n" << std::flush;
            const auto result = computer ? tybor::playTurn(player.turn, game.drawCandidates, output)
                                         : playPlayerTurn(player.turn, game.drawCandidates, input, output);
            if (result == TurnResult::InputClosed) {
                return GameEndReason::InputClosed;
            }
            refillDrawCandidates(game);
            if (result != TurnResult::Played) {
                continue;
            }
            if (!computer) {
                // Discard the remainder of the human confirmation line.
                input.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            anyonePlayed = true;

            if (!lastRound && player.turn.score >= finalRoundScore) {
                lastRound = true;
                output << player.name << " reached the " << finalRoundScore
                       << u8"-point threshold. The game ends after this round. "
                       << player.name << u8" 已达到 " << finalRoundScore << u8" 分，本轮结束后，游戏结束。\n";
            }
        }

        if (!anyonePlayed) {
            output << u8"No player can place a card. 本轮无人能出牌，进入结算。\n";
        }
        if (lastRound || !anyonePlayed) {
            output << u8"Round finished. 本轮全部结束。\n";
            return GameEndReason::ReadyForFinalScore;
        }
    }
}

} // namespace

GameEndReason playHumanVsAI(GameState& game, std::istream& input, std::ostream& output) {
    output << u8"\nHuman vs AI. 人机对打。\n";
    return playRounds(game, input, output, false);
}

GameEndReason playHumanVsHuman(GameState& game, std::istream& input, std::ostream& output) {
    output << u8"\nHuman vs human. 人人对打。\n";
    return playRounds(game, input, output, true);
}

} // namespace codex
