#ifndef CODEX_DISPLAY_STARTING_CARD_H
#define CODEX_DISPLAY_STARTING_CARD_H

#include "cards/card.h"

#include <iosfwd>

namespace codex {

void displayStartingCard(const StartingCard& card, std::ostream& output);

} // namespace codex

#endif
