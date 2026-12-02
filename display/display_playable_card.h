#ifndef CODEX_DISPLAY_PLAYABLE_CARD_H
#define CODEX_DISPLAY_PLAYABLE_CARD_H

#include "card_panel.h"
#include "turn/turn_state.h"

#include <iosfwd>

namespace codex::display {

[[nodiscard]] std::string_view playableTypeName(const PlayableCard& card);
[[nodiscard]] CardPanel makePlayableFrontPanel(const PlayableCard& card, std::string title);
void printPlayedCard(const PlayableCard& card, CardSide side, std::ostream& output);
void printPlayableCardPair(const PlayableCard& card, std::ostream& output);
void printPlayableLegend(std::ostream& output);

} // namespace codex::display

#endif
