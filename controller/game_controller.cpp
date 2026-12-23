#include "gui/game_snapshot.h"

#include "game_controller.h"

#include "game/game_state.h"
#include "game/player_agent.h"
#include "initialization/game_initialization.h"
#include "turn/turn_executor.h"

#include <algorithm>
#include <istream>
#include <ostream>
#include <stdexcept>
#include <string>

namespace codex {
namespace {

bool drawPilesExhausted(const GameState& game) {
    return game.decks.resource.empty() && game.decks.gold.empty();
}

} // namespace

GameEndReason playGame(GameState& game,
                       const std::vector<std::unique_ptr<PlayerAgent>>& agents,
                       std::istream& input, std::ostream& output) {
    if (agents.size() != game.players.size() ||
        std::any_of(agents.begin(), agents.end(), [](const auto& agent) { return !agent; })) {
        throw std::invalid_argument("A player agent is required for every seat.");
    }

    const bool passTerminal = game.mode == GameMode::Multiplayer;
    output << (passTerminal ? u8"\nHuman vs human. 人人对打。\n" : u8"\nHuman vs AI. 人机对打。\n");
    const int finalRoundScore = game.finalRoundScore;
    output << "Final-round score " << finalRoundScore << u8" points. 结算门槛 " << finalRoundScore << u8" 分。\n";

    bool hasPreviousTurn = false;
    bool lastTurnRound = false;
    for (int round = 1; ; ++round) {
        output << "\nRound " << round << u8" | 第 " << round << u8" 轮"
               << (lastTurnRound ? u8"（final turn 最后行动轮）" : "") << '\n';
        bool anyonePlayed = false;
        bool thresholdTriggered = false;

        for (std::size_t seat = 0; seat < game.players.size(); ++seat) {
            const auto& player = game.players[seat];
            const auto notify = [&](monitor::Stage stage) {
                if (monitor::observer)
                    monitor::observer->update(game, seat, round, thresholdTriggered, lastTurnRound, stage);
            };
            if (passTerminal && hasPreviousTurn) {
                notify(monitor::Stage::Pass);
                output << "\nPass the terminal to " << player.name << u8". 请把终端交给 " << player.name
                       << u8"。 Press Enter when ready. 准备好后按 Enter。\n" << std::flush;
                std::string line;
                if (!std::getline(input, line)) {
                    return GameEndReason::InputClosed;
                }
            }
            hasPreviousTurn = true;
            notify(player.control == PlayerControl::Human ? monitor::Stage::Draw
                                                          : monitor::Stage::Automatic);
            output << player.name << u8" to play. 轮到 " << player.name << u8"。\n" << std::flush;
            const TurnResult result = executeTurn(game, seat, *agents[seat], output);
            if (result == TurnResult::InputClosed) {
                return GameEndReason::InputClosed;
            }
            if (result == TurnResult::InvalidAction) {
                output << u8"Invalid action rejected; the turn was not executed. "
                          u8"非法动作已被拒绝，本回合未执行。\n";
                continue;
            }
            refillDrawCandidates(game);
            if (result != TurnResult::Played) {
                continue;
            }
            anyonePlayed = true;

            if (!lastTurnRound && !thresholdTriggered && player.turn.score >= finalRoundScore) {
                thresholdTriggered = true;
                output << player.name << " reached the " << finalRoundScore
                       << u8"-point threshold. This round will be completed, then every player takes one final turn. "
                       << player.name << u8" 已达到 " << finalRoundScore
                       << u8" 分，本轮结束后每位玩家再行动最后一次。\n";
            }
            notify(monitor::Stage::Played);
        }

        if (!anyonePlayed) {
            output << u8"No player can place a card. 本轮无人能出牌，进入结算。\n";
            return GameEndReason::ReadyForFinalScore;
        }
        if (lastTurnRound) {
            output << u8"The final turn round is complete. 最后行动轮结束，进入结算。\n";
            return GameEndReason::ReadyForFinalScore;
        }

        const bool drawExhausted = drawPilesExhausted(game);
        if (thresholdTriggered || drawExhausted) {
            if (drawExhausted) {
                output << u8"The resource and gold draw piles are empty. 资源牌堆与黄金牌堆均已抽空。\n";
            }
            output << u8"The round is finished. Each player takes one final turn. "
                      u8"本轮结束，每位玩家再行动最后一次。\n";
            lastTurnRound = true;
        }
    }
}

} // namespace codex
