#ifndef CODEX_GAME_CONTROLLER_H
#define CODEX_GAME_CONTROLLER_H

#include <iosfwd>
#include <memory>
#include <vector>

namespace codex {

struct GameState;
class PlayerAgent;

enum class GameEndReason { InputClosed, ReadyForFinalScore };

// Plays whole rounds using one injected agent per seat.
[[nodiscard]] GameEndReason playGame(GameState& game,
                                     const std::vector<std::unique_ptr<PlayerAgent>>& agents,
                                     std::istream& input, std::ostream& output);

} // namespace codex

#endif
