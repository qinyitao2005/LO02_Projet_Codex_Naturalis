#ifndef CODEX_DISPLAY_HAND_H
#define CODEX_DISPLAY_HAND_H

#include "turn_state.h"

#include <iosfwd>

namespace codex {

void displayHand(const Hand& hand, std::ostream& output);

} // namespace codex

#endif
