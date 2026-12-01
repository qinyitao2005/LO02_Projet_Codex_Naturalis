#include "display_board_preview.h"

#include <algorithm>
#include <iomanip>
#include <map>
#include <ostream>
#include <string>
#include <utility>

namespace codex {

void displayBoardPreview(const Board& board, const PlacementOptions& options, std::ostream& output) {
    if (board.empty()) {
        return;
    }

    auto first = board.front().position;
    auto last = first;
    std::map<std::pair<int, int>, std::string> cells;
    for (const auto& card : board) {
        const auto [x, y] = card.position;
        cells[{x, y}] = "A";
        first = {std::min(first.x, x), std::min(first.y, y)};
        last = {std::max(last.x, x), std::max(last.y, y)};
    }
    for (const auto [x, y] : options.blocked) {
        cells[{x, y}] = "X";
    }
    for (std::size_t index = 0; index < options.legal.size(); ++index) {
        const auto [x, y] = options.legal[index];
        cells[{x, y}] = std::to_string(index + 1);
    }

    output << u8"Board 棋盘\n";
    const auto width = static_cast<int>(std::to_string(options.legal.size()).size());
    for (int y = first.y - 1; y <= last.y + 1; ++y) {
        for (int x = first.x - 1; x <= last.x + 1; ++x) {
            if (x != first.x - 1) {
                output << ' ';
            }
            const auto cell = cells.find({x, y});
            output << std::setw(width) << (cell == cells.end() ? "O" : cell->second);
        }
        output << '\n';
    }
    output << u8"A = placed 已放牌   O = outside 非落点   X = blocked corner 无可用角槽\n";
}

} // namespace codex
