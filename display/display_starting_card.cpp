#include "display_starting_card.h"

#include "card_panel.h"

#include <ostream>
#include <utility>

namespace codex {
namespace {

std::string makeCornerRow(CornerContent left, CornerContent right) {
    std::string row(display::cardWidth, ' ');
    row[1] = display::cornerSymbol(left);
    row[display::cardWidth - 2] = display::cornerSymbol(right);
    return row;
}

display::CardPanel makeSidePanel(std::string title, const std::array<CornerContent, 4>& corners) {
    display::CardPanel panel{std::move(title), {}};
    panel.body.front() = makeCornerRow(corners[0], corners[1]);
    panel.body.back() = makeCornerRow(corners[3], corners[2]);
    return panel;
}

} // namespace

void displayStartingCard(const StartingCard& card, std::ostream& output) {
    const auto& front = card.getFront();
    const auto& back = card.getBack();
    const auto frontPanel = makeSidePanel(u8"[1] Front 正面", {front.front1, front.front2, front.front3, front.front4});
    auto backPanel = makeSidePanel(u8"[2] Back 背面", {back.back1, back.back2, back.back3, back.back4});

    if (!back.centralResources.empty()) {
        std::string center = u8"Center 中央资源:";
        for (const auto resource : back.centralResources) {
            center += ' ';
            center += display::cornerSymbol(static_cast<CornerContent>(resource));
        }
        backPanel.body[2] = display::centerOnCard(center);
    }

    display::printCardPair(frontPanel, backPanel, output);
    output << display::kingdomLegend << u8"\n.=Empty corner 空角\n";
}

} // namespace codex
