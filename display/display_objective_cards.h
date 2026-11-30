#ifndef CODEX_DISPLAY_OBJECTIVE_CARDS_H
#define CODEX_DISPLAY_OBJECTIVE_CARDS_H

#include "cards/card.h"

#include <array>
#include <iosfwd>

namespace codex {

void displayObjectiveCards(const std::array<ObjectiveCard, 2>& cards, std::ostream& output);

} // namespace codex

#endif
