#include "test_framework.h"
#include "test_helpers.h"

#include "scoring/objective_score.h"
#include "turn/board_symbols.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <random>
#include <utility>
#include <vector>

using namespace codex;
using namespace test_helpers;

namespace {

int bruteMaxDisjoint(const std::vector<std::uint32_t>& masks) {
    int best = 0;
    std::function<void(std::size_t, std::uint32_t, int)> search =
        [&](std::size_t start, std::uint32_t used, int count) {
            if (count > best) {
                best = count;
            }
            for (std::size_t i = start; i < masks.size(); ++i) {
                if ((masks[i] & used) == 0) {
                    search(i + 1, used | masks[i], count + 1);
                }
            }
        };
    search(0, 0, 0);
    return best;
}

} // namespace

TEST_CASE(Objective_resource_and_item_groups_round_down) {
    const std::array<CornerContent, 4> fourPlants{
        CornerContent::Plant, CornerContent::Plant, CornerContent::Plant, CornerContent::Plant};
    const std::array<CornerContent, 4> onePlant{
        CornerContent::Plant, CornerContent::Empty, CornerContent::Empty, CornerContent::Empty};
    Board plantBoard{placed(BoardCard{startingCard(fourPlants)}, {0, 0}),
                     placed(BoardCard{startingCard(onePlant)}, {2, 2})};
    CHECK_EQ(calculateObjectiveScore(plantBoard, threeSame(Kingdom::Plant, 2)), 2);

    const std::array<CornerContent, 4> threeQuills{
        CornerContent::Quill, CornerContent::Quill, CornerContent::Quill, CornerContent::Empty};
    Board quillBoard{placed(BoardCard{startingCard(threeQuills)}, {0, 0})};
    CHECK_EQ(calculateObjectiveScore(quillBoard, twoSame(CornerContent::Quill, 2)), 2);

    const std::array<CornerContent, 4> twoQuills{
        CornerContent::Quill, CornerContent::Quill, CornerContent::Empty, CornerContent::Empty};
    const std::array<CornerContent, 4> twoInkwells{
        CornerContent::Inkwell, CornerContent::Inkwell, CornerContent::Empty, CornerContent::Empty};
    const std::array<CornerContent, 4> oneManuscript{
        CornerContent::Manuscript, CornerContent::Empty, CornerContent::Empty, CornerContent::Empty};
    Board mixedBoard{placed(BoardCard{startingCard(twoQuills)}, {0, 0}),
                     placed(BoardCard{startingCard(twoInkwells)}, {2, 2}),
                     placed(BoardCard{startingCard(oneManuscript)}, {4, 4})};
    CHECK_EQ(calculateObjectiveScore(mixedBoard, oneEach(3)), 3);
    CHECK_EQ(calculateObjectiveScore(mixedBoard, twoSame(CornerContent::Inkwell, 2)), 2);
    CHECK_EQ(calculateObjectiveScore(mixedBoard, twoSame(CornerContent::Manuscript, 2)), 0);
}

TEST_CASE(Objective_pattern_matching_overlaps_use_maximum_disjoint_groups) {
    const std::array<ObjectivePatternPosition, 3> trianglePositions{
        ObjectivePatternPosition{0, 0, Kingdom::Plant},
        ObjectivePatternPosition{1, 1, Kingdom::Plant},
        ObjectivePatternPosition{2, 0, Kingdom::Plant}};
    const auto triangle = pattern(3, trianglePositions);

    Board single{placed(kingdomCard(Kingdom::Plant), {0, 0}),
                 placed(kingdomCard(Kingdom::Plant), {1, 1}),
                 placed(kingdomCard(Kingdom::Plant), {2, 0})};
    CHECK_EQ(calculateObjectiveScore(single, triangle), 3);

    // Two matches share the centre card; a third match is disjoint. The best
    // answer is two groups, not three (all matches) and not one.
    Board overlapping{placed(kingdomCard(Kingdom::Plant), {0, 0}),
                      placed(kingdomCard(Kingdom::Plant), {1, 1}),
                      placed(kingdomCard(Kingdom::Plant), {2, 0}),
                      placed(kingdomCard(Kingdom::Plant), {0, 2}),
                      placed(kingdomCard(Kingdom::Plant), {2, 2}),
                      placed(kingdomCard(Kingdom::Plant), {10, 10}),
                      placed(kingdomCard(Kingdom::Plant), {11, 11}),
                      placed(kingdomCard(Kingdom::Plant), {12, 10})};
    CHECK_EQ(calculateObjectiveScore(overlapping, triangle), 6);
}

TEST_CASE(Starting_card_contributes_resources_but_not_patterns) {
    const std::array<ObjectivePatternPosition, 3> positions{
        ObjectivePatternPosition{0, 0, Kingdom::Plant},
        ObjectivePatternPosition{1, 1, Kingdom::Plant},
        ObjectivePatternPosition{2, 0, Kingdom::Plant}};
    const auto objective = pattern(2, positions);

    Board withStarting{
        placed(BoardCard{startingCard(emptyCorners, emptyCorners, {Kingdom::Plant})},
               {0, 0}, CardSide::Back),
        placed(kingdomCard(Kingdom::Plant), {1, 1}),
        placed(kingdomCard(Kingdom::Plant), {2, 0})};
    CHECK_EQ(calculateObjectiveScore(withStarting, objective), 0);
    const auto counts = countVisibleSymbols(withStarting);
    CHECK_EQ(counts[static_cast<std::size_t>(CornerContent::Plant)], 1);

    Board withResource = withStarting;
    withResource[0] = placed(kingdomCard(Kingdom::Plant), {0, 0});
    CHECK_EQ(calculateObjectiveScore(withResource, objective), 2);
}

TEST_CASE(Objective_pattern_count_matches_bruteforce_random_boards) {
    std::mt19937 rng(987654321);
    std::uniform_int_distribution<int> chance(0, 99);
    std::uniform_int_distribution<int> kingdomDist(1, 2);

    for (int iteration = 0; iteration < 150; ++iteration) {
        struct TestCard {
            int x;
            int y;
            int kingdom;
        };
        std::vector<TestCard> cards;
        const bool uniformKingdom = iteration % 3 == 0;
        for (int y = 0; y < 4 && cards.size() < 10; ++y) {
            for (int x = 0; x < 4 && cards.size() < 10; ++x) {
                if (chance(rng) < 60) {
                    cards.push_back({x, y, uniformKingdom ? 1 : kingdomDist(rng)});
                }
            }
        }
        if (cards.size() < 3) {
            continue;
        }

        std::array<ObjectivePatternPosition, 3> positions{
            ObjectivePatternPosition{0, 0, static_cast<Kingdom>(uniformKingdom ? 1 : kingdomDist(rng))},
            ObjectivePatternPosition{1, 1, static_cast<Kingdom>(uniformKingdom ? 1 : kingdomDist(rng))},
            ObjectivePatternPosition{2, 0, static_cast<Kingdom>(uniformKingdom ? 1 : kingdomDist(rng))}};
        if (iteration % 2 == 1) {
            positions[2] = ObjectivePatternPosition{2, 2, positions[2].kingdom};
        }

        Board board;
        std::map<std::pair<int, int>, std::pair<int, int>> byCoordinate;
        for (std::size_t index = 0; index < cards.size(); ++index) {
            board.push_back(placed(kingdomCard(static_cast<Kingdom>(cards[index].kingdom)),
                                   {cards[index].x, cards[index].y}));
            byCoordinate.emplace(std::make_pair(cards[index].x, cards[index].y),
                                 std::make_pair(static_cast<int>(index), cards[index].kingdom));
        }

        std::vector<std::uint32_t> matchMasks;
        const auto& first = positions.front();
        for (const auto& anchor : cards) {
            if (anchor.kingdom != static_cast<int>(first.kingdom)) {
                continue;
            }
            std::uint32_t mask = 0;
            bool matches = true;
            for (const auto& required : positions) {
                const auto found = byCoordinate.find(
                    {anchor.x - first.dx + required.dx, anchor.y - first.dy + required.dy});
                if (found == byCoordinate.end() ||
                    found->second.second != static_cast<int>(required.kingdom)) {
                    matches = false;
                    break;
                }
                const auto bit = std::uint32_t{1} << static_cast<unsigned>(found->second.first);
                if ((mask & bit) != 0) {
                    matches = false;
                    break;
                }
                mask |= bit;
            }
            if (matches) {
                matchMasks.push_back(mask);
            }
        }

        const int expected = bruteMaxDisjoint(matchMasks);
        const int actual = calculateObjectiveScore(board, pattern(1, positions));
        CHECK_EQ(actual, expected);
    }
}
