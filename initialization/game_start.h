#ifndef CODEX_GAME_START_H
#define CODEX_GAME_START_H

#include "game/game_setup.h"

#include <iosfwd>
#include <optional>

namespace codex {

[[nodiscard]] std::optional<GameSetup> readGameSetup(std::istream& input, std::ostream& output);

} // namespace codex

#endif
