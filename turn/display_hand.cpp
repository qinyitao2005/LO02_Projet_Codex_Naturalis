#include "display_hand.h"

#include "display/display_playable_card.h"

#include <ostream>

namespace codex {

void displayHand(const Hand& hand, std::ostream& output) {
    output << u8"Hand 当前手牌\n";
    for (std::size_t index = 0; index < hand.size(); ++index) {
        const auto& card = hand[index];
        output << '[' << index + 1 << "] " << display::playableTypeName(card) << '\n';
        display::printPlayableCardPair(card, output);
    }
    display::printPlayableLegend(output);
}

} // namespace codex
