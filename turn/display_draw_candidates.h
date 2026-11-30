#ifndef CODEX_DISPLAY_DRAW_CANDIDATES_H
#define CODEX_DISPLAY_DRAW_CANDIDATES_H

#include "turn_state.h"

#include <iosfwd>

namespace codex {

void displayDrawCandidates(const DrawCandidates& candidates, std::ostream& output);

} // namespace codex

#endif
