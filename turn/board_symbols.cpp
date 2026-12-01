#include "board_symbols.h"

namespace codex {

SymbolCounts countVisibleSymbols(const Board& board) {
    SymbolCounts counts{};
    for (const auto& card : board) {
        const auto corners = card.corners();
        for (std::size_t index = 0; index < corners.size(); ++index) {
            const auto content = corners[index];
            if (!card.covered[index] && content != CornerContent::Empty && content != CornerContent::Dead) {
                ++counts[static_cast<std::size_t>(content)];
            }
        }
        if (card.side == CardSide::Back) {
            for (const auto resource : card.baseCard().getBack().centralResources) {
                ++counts[static_cast<std::size_t>(resource)];
            }
        }
    }
    return counts;
}

} // namespace codex
