#include "display_objective_cards.h"

#include "card_panel.h"

#include <algorithm>
#include <cstdint>
#include <ostream>
#include <type_traits>

namespace codex {
namespace {

void drawPattern(display::CardPanel& panel, const ThreeCardPattern& pattern) {
    int minX = pattern.positions.front().dx;
    int maxX = minX;
    int minY = pattern.positions.front().dy;
    int maxY = minY;
    for (const auto& position : pattern.positions) {
        minX = std::min(minX, position.dx);
        maxX = std::max(maxX, position.dx);
        minY = std::min(minY, position.dy);
        maxY = std::max(maxY, position.dy);
    }

    const auto width = static_cast<std::int64_t>(maxX) - minX + 1;
    const auto height = static_cast<std::int64_t>(maxY) - minY + 1;
    constexpr std::size_t firstPatternRow = 2;
    if (width > static_cast<std::int64_t>((display::cardWidth + 1) / 2) || height > 3) {
        for (std::size_t i = 0; i < pattern.positions.size(); ++i) {
            const auto& position = pattern.positions[i];
            const auto symbol = display::cornerSymbol(static_cast<CornerContent>(position.kingdom));
            panel.body[firstPatternRow + i] = std::string{" "} + symbol + "(" +
                std::to_string(position.dx) + "," + std::to_string(position.dy) + ")";
        }
        return;
    }

    std::array<std::string, 3> rows;
    for (std::size_t y = 0; y < static_cast<std::size_t>(height); ++y) {
        rows[y].assign(static_cast<std::size_t>(width * 2 - 1), ' ');
        for (std::size_t x = 0; x < rows[y].size(); x += 2) {
            rows[y][x] = '.';
        }
    }
    for (const auto& position : pattern.positions) {
        const auto x = static_cast<std::size_t>(position.dx - minX);
        const auto y = static_cast<std::size_t>(position.dy - minY);
        rows[y][x * 2] = display::cornerSymbol(static_cast<CornerContent>(position.kingdom));
    }
    for (std::size_t y = 0; y < static_cast<std::size_t>(height); ++y) {
        panel.body[firstPatternRow + y] = display::centerOnCard(rows[y]);
    }
}

display::CardPanel makeObjectivePanel(const ObjectiveCard& card, int number) {
    display::CardPanel panel{'[' + std::to_string(number) + "] ", {}};
    const auto points = "+" + std::to_string(card.getPointsPerGroup());
    const auto name = [](auto symbol) {
        const auto index = static_cast<std::size_t>(symbol);
        return std::string{cornerContentNames.at(index)} + " " +
               std::string{display::chineseCornerNames.at(index)};
    };

    std::visit([&](const auto& condition) {
        using Condition = std::decay_t<decltype(condition)>;
        if constexpr (std::is_same_v<Condition, ThreeCardPattern>) {
            panel.title += u8"Pattern objective 图案目标";
            panel.body[0] = " " + points + u8" per pattern 每个图案 " + points + u8" 分";
            drawPattern(panel, condition);
        } else {
            panel.body[0] = " " + points + u8" per set 每组 " + points + u8" 分";
            if constexpr (std::is_same_v<Condition, ThreeSameResources>) {
                panel.title += u8"Resource objective 资源目标";
                panel.body[2] = " 3 x " + name(condition.kingdom);
            } else if constexpr (std::is_same_v<Condition, TwoSameItems>) {
                panel.title += u8"Item objective 物品目标";
                panel.body[2] = " 2 x " + name(condition.item);
            } else if constexpr (std::is_same_v<Condition, OneOfEachItem>) {
                panel.title += u8"Mixed item objective 混合物品目标";
                panel.body[2] = " 1 x " + name(CornerContent::Quill);
                panel.body[3] = " 1 x " + name(CornerContent::Inkwell);
                panel.body[4] = " 1 x " + name(CornerContent::Manuscript);
            }
        }
    }, card.getCondition());
    return panel;
}

} // namespace

void displayObjectiveCards(const std::array<ObjectiveCard, 2>& cards, std::ostream& output) {
    display::printCardPair(makeObjectivePanel(cards[0], 1), makeObjectivePanel(cards[1], 2), output);
    if (std::holds_alternative<ThreeCardPattern>(cards[0].getCondition()) ||
        std::holds_alternative<ThreeCardPattern>(cards[1].getCondition())) {
        output << display::kingdomLegend << u8"\n.=No requirement 无位置要求\n";
    }
}

} // namespace codex
