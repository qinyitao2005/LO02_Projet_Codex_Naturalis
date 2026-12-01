#ifndef CODEX_GAME_CONTROLLER_H
#define CODEX_GAME_CONTROLLER_H

#include <iosfwd>

namespace codex {

struct GameState;

enum class GameEndReason { NotImplemented, InputClosed, ReadyForFinalScore };

// Settle at the end of the round if someone reached its score threshold or no player could play.
[[nodiscard]] GameEndReason playHumanVsAI(GameState& game, std::istream& input, std::ostream& output);
[[nodiscard]] GameEndReason playHumanVsHuman(GameState& game, std::istream& input, std::ostream& output);

} // namespace codex

#endif
