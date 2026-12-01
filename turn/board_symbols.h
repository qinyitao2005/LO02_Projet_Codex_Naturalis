#ifndef CODEX_BOARD_SYMBOLS_H
#define CODEX_BOARD_SYMBOLS_H

#include "turn_state.h"

namespace codex {

using SymbolCounts = std::array<int, cornerContentNames.size()>;

[[nodiscard]] SymbolCounts countVisibleSymbols(const Board& board);

} // namespace codex

#endif
