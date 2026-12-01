#include "display_draw_candidates.h"

#include "display/display_playable_card.h"

#include <ostream>
#include <string>
#include <utility>

namespace codex {
namespace {

display::CardPanel makeCandidatePanel(const DrawCandidates& candidates, std::size_t index) {
    std::string title = '[' + std::to_string(index + 1) + "] ";
    if (const auto& card = candidates[index]) {
        title += display::playableTypeName(*card);
        return display::makePlayableFrontPanel(*card, std::move(title));
    }
    title += u8"Empty 空";
    return {std::move(title), {}};
}

} // namespace

void displayDrawCandidates(const DrawCandidates& candidates, std::ostream& output) {
    output << u8"Draw candidates 公共候选牌\n";
    for (std::size_t index = 0; index < candidates.size(); index += 2) {
        display::printCardPair(makeCandidatePanel(candidates, index),
                               makeCandidatePanel(candidates, index + 1), output);
    }
    display::printPlayableLegend(output);
}

} // namespace codex
