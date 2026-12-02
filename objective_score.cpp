#include "objective_score.h"

#include "turn/board_symbols.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <iterator>
#include <map>
#include <type_traits>
#include <utility>
#include <vector>

namespace codex {
namespace {

using Coordinate = std::pair<std::int64_t, std::int64_t>;
using PatternMatch = std::array<Coordinate, 3>;

bool shareCard(const PatternMatch& first, const PatternMatch& second) {
    return std::any_of(first.begin(), first.end(), [&](const auto& coordinate) {
        return std::find(second.begin(), second.end(), coordinate) != second.end();
    });
}

int countDisjointMatches(std::vector<PatternMatch> matches) {
    if (matches.empty()) {
        return 0;
    }

    const auto selected = matches.back();
    matches.pop_back();
    std::vector<PatternMatch> compatible;
    compatible.reserve(matches.size());
    std::copy_if(matches.begin(), matches.end(), std::back_inserter(compatible),
                 [&](const auto& match) { return !shareCard(selected, match); });

    const auto conflicts = matches.size() - compatible.size();
    const int withSelected = 1 + countDisjointMatches(std::move(compatible));
    // With at most one conflict, an optimal result can always include this match.
    if (conflicts <= 1) {
        return withSelected;
    }
    return std::max(withSelected, countDisjointMatches(std::move(matches)));
}

int countPatterns(const Board& board, const ThreeCardPattern& pattern) {
    std::map<Coordinate, Kingdom> kingdoms;
    for (const auto& placed : board) {
        const auto& card = placed.baseCard();
        const auto& resources = card.getBack().centralResources;
        if (card.getType() != CardType::Starting && !resources.empty()) {
            kingdoms.emplace(Coordinate{placed.position.x, placed.position.y}, resources.front());
        }
    }

    std::vector<PatternMatch> matches;
    const auto& first = pattern.positions.front();
    for (const auto& [position, kingdom] : kingdoms) {
        if (kingdom != first.kingdom) {
            continue;
        }

        PatternMatch match{};
        std::size_t index = 0;
        for (const auto& required : pattern.positions) {
            const Coordinate coordinate{
                position.first - first.dx + required.dx,
                position.second - first.dy + required.dy
            };
            const auto card = kingdoms.find(coordinate);
            if (card == kingdoms.end() || card->second != required.kingdom) {
                break;
            }
            match[index++] = coordinate;
        }
        if (index == match.size() && match[0] != match[1] && match[0] != match[2] && match[1] != match[2]) {
            matches.push_back(match);
        }
    }
    return countDisjointMatches(std::move(matches));
}

} // namespace

int calculateObjectiveScore(const Board& board, const ObjectiveCard& objective) {
    const int groups = std::visit([&](const auto& condition) {
        using Condition = std::decay_t<decltype(condition)>;
        if constexpr (std::is_same_v<Condition, ThreeCardPattern>) {
            return countPatterns(board, condition);
        } else {
            const auto counts = countVisibleSymbols(board);
            if constexpr (std::is_same_v<Condition, ThreeSameResources>) {
                return counts[static_cast<std::size_t>(condition.kingdom)] / 3;
            } else if constexpr (std::is_same_v<Condition, TwoSameItems>) {
                return counts[static_cast<std::size_t>(condition.item)] / 2;
            } else if constexpr (std::is_same_v<Condition, OneOfEachItem>) {
                return std::min({counts[static_cast<std::size_t>(CornerContent::Quill)],
                                 counts[static_cast<std::size_t>(CornerContent::Inkwell)],
                                 counts[static_cast<std::size_t>(CornerContent::Manuscript)]});
            }
        }
    }, objective.getCondition());
    return groups * objective.getPointsPerGroup();
}

} // namespace codex
