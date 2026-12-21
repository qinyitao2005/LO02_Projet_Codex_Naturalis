#include "test_framework.h"
#include "test_helpers.h"

#include "cards/card_generator.h"
#include "turn/board_symbols.h"
#include "turn/card_actions.h"
#include "turn/check_placement.h"
#include "turn/scan_legal_positions.h"

#include <array>
#include <cstddef>
#include <random>
#include <tuple>
#include <variant>

using namespace codex;
using namespace test_helpers;

namespace {

std::size_t indexOf(CornerContent content) {
    return static_cast<std::size_t>(content);
}

bool sameFaces(const Card& first, const Card& second) {
    const auto& aFront = first.getFront();
    const auto& bFront = second.getFront();
    const auto& aBack = first.getBack();
    const auto& bBack = second.getBack();
    return std::tie(aFront.front1, aFront.front2, aFront.front3, aFront.front4) ==
           std::tie(bFront.front1, bFront.front2, bFront.front3, bFront.front4) &&
           std::tie(aBack.back1, aBack.back2, aBack.back3, aBack.back4, aBack.centralResources) ==
           std::tie(bBack.back1, bBack.back2, bBack.back3, bBack.back4, bBack.centralResources);
}

bool sameResource(const ResourceCard& first, const ResourceCard& second) {
    return sameFaces(first, second) && first.getFrontPoints() == second.getFrontPoints();
}

bool sameGold(const GoldCardRecord& first, const GoldCardRecord& second) {
    return sameFaces(first.card, second.card) &&
           first.card.getFrontPoints() == second.card.getFrontPoints() &&
           first.card.getFrontConditions() == second.card.getFrontConditions() &&
           first.scoringMode == second.scoringMode &&
           first.pointsPerUnit == second.pointsPerUnit &&
           first.scoringItem == second.scoringItem;
}

bool sameObjective(const ObjectiveCard& first, const ObjectiveCard& second) {
    const auto& a = first.getCondition();
    const auto& b = second.getCondition();
    if (first.getPointsPerGroup() != second.getPointsPerGroup() || a.index() != b.index()) {
        return false;
    }
    if (const auto* x = std::get_if<ThreeSameResources>(&a)) {
        return x->kingdom == std::get<ThreeSameResources>(b).kingdom;
    }
    if (const auto* x = std::get_if<TwoSameItems>(&a)) {
        return x->item == std::get<TwoSameItems>(b).item;
    }
    if (std::holds_alternative<OneOfEachItem>(a)) {
        return true;
    }
    if (const auto* x = std::get_if<ThreeCardPattern>(&a)) {
        const auto& y = std::get<ThreeCardPattern>(b);
        for (std::size_t i = 0; i < x->positions.size(); ++i) {
            if (x->positions[i].dx != y.positions[i].dx ||
                x->positions[i].dy != y.positions[i].dy ||
                x->positions[i].kingdom != y.positions[i].kingdom) {
                return false;
            }
        }
        return true;
    }
    return false;
}

} // namespace

TEST_CASE(Deck_generation_counts_and_seed_reproducibility) {
    std::mt19937 firstRng(20261220);
    const auto starting = generateStartingCards(firstRng);
    const auto resource = generateResourceCards(firstRng);
    const auto gold = generateGoldCards(firstRng);
    const auto objective = generateObjectiveCards();

    CHECK_EQ(starting.size(), std::size_t{6});
    CHECK_EQ(resource.size(), std::size_t{40});
    CHECK_EQ(gold.size(), std::size_t{40});
    CHECK_EQ(objective.size(), std::size_t{16});

    std::size_t fixedCount = 0;
    std::size_t itemCount = 0;
    std::size_t cornerCount = 0;
    for (const auto& record : gold) {
        switch (record.scoringMode) {
        case GoldScoringMode::Fixed:
            ++fixedCount;
            break;
        case GoldScoringMode::PerItem:
            ++itemCount;
            break;
        case GoldScoringMode::PerCoveredCorner:
            ++cornerCount;
            break;
        }
    }
    CHECK_EQ(fixedCount, std::size_t{16});
    CHECK_EQ(itemCount, std::size_t{12});
    CHECK_EQ(cornerCount, std::size_t{12});

    std::mt19937 secondRng(20261220);
    const auto startingAgain = generateStartingCards(secondRng);
    const auto resourceAgain = generateResourceCards(secondRng);
    const auto goldAgain = generateGoldCards(secondRng);
    const auto objectiveAgain = generateObjectiveCards();

    CHECK_EQ(startingAgain.size(), starting.size());
    CHECK_EQ(resourceAgain.size(), resource.size());
    CHECK_EQ(goldAgain.size(), gold.size());
    CHECK_EQ(objectiveAgain.size(), objective.size());
    for (std::size_t i = 0; i < starting.size(); ++i) {
        CHECK(sameFaces(starting[i], startingAgain[i]));
    }
    for (std::size_t i = 0; i < resource.size(); ++i) {
        CHECK(sameResource(resource[i], resourceAgain[i]));
    }
    for (std::size_t i = 0; i < gold.size(); ++i) {
        CHECK(sameGold(gold[i], goldAgain[i]));
    }
    for (std::size_t i = 0; i < objective.size(); ++i) {
        CHECK(sameObjective(objective[i], objectiveAgain[i]));
    }

    std::mt19937 differentRng(20261221);
    const auto differentStarting = generateStartingCards(differentRng);
    bool startingDiffers = false;
    for (std::size_t i = 0; i < starting.size(); ++i) {
        if (!sameFaces(starting[i], differentStarting[i])) {
            startingDiffers = true;
        }
    }
    CHECK(startingDiffers);
}

TEST_CASE(Placement_requires_a_diagonal_neighbour) {
    Board board{placed(BoardCard{startingCard()}, {0, 0})};
    CHECK(checkPlacement(board, {0, 0}).status == PlacementStatus::InvalidPosition);
    CHECK(checkPlacement(board, {1, 0}).status == PlacementStatus::InvalidPosition);
    CHECK(checkPlacement(board, {0, 1}).status == PlacementStatus::InvalidPosition);
    CHECK(checkPlacement(board, {2, 2}).status == PlacementStatus::InvalidPosition);
    CHECK(checkPlacement(board, {1, 1}).status == PlacementStatus::Legal);

    const auto diagonal = checkPlacement(board, {1, 1});
    CHECK_EQ(diagonal.coveredCorners.size(), std::size_t{1});
    CHECK_EQ(diagonal.coveredCorners[0].cardIndex, std::size_t{0});
    CHECK(diagonal.coveredCorners[0].corner == CardCorner::BottomRight);

    const auto options = scanLegalPositions(board);
    CHECK_EQ(options.legal.size(), std::size_t{4});
    CHECK(options.blocked.empty());
}

TEST_CASE(Placement_blocks_dead_and_covered_corners) {
    auto deadFront = emptyCorners;
    deadFront[2] = CornerContent::Dead;
    Board deadBoard{placed(BoardCard{startingCard(deadFront)}, {0, 0})};

    CHECK(checkPlacement(deadBoard, {1, 1}).status == PlacementStatus::BlockedCorner);
    const auto deadOptions = scanLegalPositions(deadBoard);
    CHECK_EQ(deadOptions.legal.size(), std::size_t{3});
    CHECK_EQ(deadOptions.blocked.size(), std::size_t{1});
    CHECK(deadOptions.blocked.front().x == 1 && deadOptions.blocked.front().y == 1);

    Board coveredBoard{placed(BoardCard{startingCard()}, {0, 0})};
    coveredBoard[0].covered[2] = true;
    CHECK(checkPlacement(coveredBoard, {1, 1}).status == PlacementStatus::BlockedCorner);

    Board board{placed(BoardCard{startingCard()}, {0, 0})};
    const auto check = checkPlacement(board, {1, 1});
    CHECK(check.status == PlacementStatus::Legal);
    CHECK_EQ(check.coveredCorners.size(), std::size_t{1});

    const int points = applyCardPlacement(board, PlayableCard{resourceCard(0)}, CardSide::Back,
                                          {1, 1}, check.coveredCorners);
    CHECK_EQ(points, 0);
    CHECK(board[0].covered[2]);
    CHECK_EQ(board.size(), std::size_t{2});

    const auto optionsAfter = scanLegalPositions(board);
    for (const auto& position : optionsAfter.legal) {
        CHECK(!(position.x == 1 && position.y == 1));
    }
    CHECK(checkPlacement(board, {1, 1}).status != PlacementStatus::Legal);
}

TEST_CASE(Placement_can_cover_two_corners_at_once) {
    Board board{placed(BoardCard{startingCard()}, {0, 0}),
                placed(BoardCard{startingCard()}, {1, 1}),
                placed(BoardCard{startingCard()}, {-1, 1})};

    const auto check = checkPlacement(board, {0, 2});
    CHECK(check.status == PlacementStatus::Legal);
    CHECK_EQ(check.coveredCorners.size(), std::size_t{2});
    for (const auto& covered : check.coveredCorners) {
        CHECK(board[covered.cardIndex].corners()[static_cast<std::size_t>(covered.corner)] ==
              CornerContent::Empty);
    }

    const int points = applyCardPlacement(board, PlayableCard{resourceCard(0)}, CardSide::Back,
                                          {0, 2}, check.coveredCorners);
    CHECK_EQ(points, 0);
    CHECK(board[1].covered[3]);
    CHECK(board[2].covered[2]);
}

TEST_CASE(Visible_symbols_respect_coverage_and_back_centres) {
    const std::array<CornerContent, 4> frontA{
        CornerContent::Plant, CornerContent::Quill, CornerContent::Dead, CornerContent::Empty};
    const std::array<CornerContent, 4> backB{
        CornerContent::Animal, CornerContent::Empty, CornerContent::Dead, CornerContent::Insect};
    const std::array<CornerContent, 4> frontC{
        CornerContent::Manuscript, CornerContent::Manuscript, CornerContent::Inkwell, CornerContent::Empty};

    Board board{placed(BoardCard{startingCard(frontA)}, {0, 0}),
                placed(BoardCard{resourceCard(0, emptyCorners, backB, {Kingdom::Fungus, Kingdom::Fungus})},
                       {2, 2}, CardSide::Back),
                placed(BoardCard{resourceCard(0, frontC)}, {4, 4})};

    const auto counts = countVisibleSymbols(board);
    CHECK_EQ(counts[indexOf(CornerContent::Plant)], 1);
    CHECK_EQ(counts[indexOf(CornerContent::Quill)], 1);
    CHECK_EQ(counts[indexOf(CornerContent::Animal)], 1);
    CHECK_EQ(counts[indexOf(CornerContent::Insect)], 1);
    CHECK_EQ(counts[indexOf(CornerContent::Fungus)], 2);
    CHECK_EQ(counts[indexOf(CornerContent::Inkwell)], 1);
    CHECK_EQ(counts[indexOf(CornerContent::Manuscript)], 2);
    CHECK_EQ(counts[indexOf(CornerContent::Empty)], 0);
    CHECK_EQ(counts[indexOf(CornerContent::Dead)], 0);

    Board coveredBoard = board;
    coveredBoard[0].covered[1] = true;
    const auto coveredCounts = countVisibleSymbols(coveredBoard);
    CHECK_EQ(coveredCounts[indexOf(CornerContent::Quill)], 0);
    CHECK_EQ(coveredCounts[indexOf(CornerContent::Plant)], 1);

    Board startingBackBoard{placed(BoardCard{startingCard(emptyCorners, emptyCorners,
                                                         {Kingdom::Plant, Kingdom::Fungus})},
                                   {0, 0}, CardSide::Back)};
    const auto startingBackCounts = countVisibleSymbols(startingBackBoard);
    CHECK_EQ(startingBackCounts[indexOf(CornerContent::Plant)], 1);
    CHECK_EQ(startingBackCounts[indexOf(CornerContent::Fungus)], 1);

    Board startingFrontBoard{placed(BoardCard{startingCard(emptyCorners, emptyCorners, {Kingdom::Plant})},
                                    {0, 0}, CardSide::Front)};
    const auto startingFrontCounts = countVisibleSymbols(startingFrontBoard);
    CHECK_EQ(startingFrontCounts[indexOf(CornerContent::Plant)], 0);
}

TEST_CASE(Immediate_scoring_for_resource_and_gold_cards) {
    // Resource card front / back.
    Board resourceFrontBoard{placed(BoardCard{startingCard()}, {0, 0})};
    auto check = checkPlacement(resourceFrontBoard, {1, 1});
    CHECK_EQ(applyCardPlacement(resourceFrontBoard, PlayableCard{resourceCard(1)}, CardSide::Front,
                                {1, 1}, check.coveredCorners), 1);
    CHECK(resourceFrontBoard.front().baseCard().getType() == CardType::Starting);
    CHECK(resourceFrontBoard.back().baseCard().getType() == CardType::Resource);

    Board resourceBackBoard{placed(BoardCard{startingCard()}, {0, 0})};
    check = checkPlacement(resourceBackBoard, {1, 1});
    CHECK_EQ(applyCardPlacement(resourceBackBoard, PlayableCard{resourceCard(1)}, CardSide::Back,
                                {1, 1}, check.coveredCorners), 0);

    // Fixed-value gold card.
    const GoldCardRecord fixedGold = goldRecord(3, {0, 0, 0, 0}, emptyCorners, GoldScoringMode::Fixed);
    Board fixedBoard{placed(BoardCard{startingCard()}, {0, 0})};
    check = checkPlacement(fixedBoard, {1, 1});
    CHECK_EQ(applyCardPlacement(fixedBoard, PlayableCard{fixedGold}, CardSide::Front, {1, 1},
                                check.coveredCorners), 3);
    CHECK(fixedBoard.back().baseCard().getType() == CardType::Gold);

    // Item gold: newly placed item counts, covered items do not.
    const std::array<CornerContent, 4> twoQuills{
        CornerContent::Quill, CornerContent::Quill, CornerContent::Empty, CornerContent::Empty};
    const std::array<CornerContent, 4> oneQuill{
        CornerContent::Quill, CornerContent::Empty, CornerContent::Empty, CornerContent::Dead};
    const GoldCardRecord itemGold =
        goldRecord(0, {0, 0, 0, 0}, oneQuill, GoldScoringMode::PerItem, 1, CornerContent::Quill);

    Board itemBoard{placed(BoardCard{startingCard(twoQuills)}, {0, 0})};
    check = checkPlacement(itemBoard, {1, 1});
    CHECK_EQ(applyCardPlacement(itemBoard, PlayableCard{itemGold}, CardSide::Front, {1, 1},
                                check.coveredCorners), 3);

    Board coveredItemBoard{placed(BoardCard{startingCard(twoQuills)}, {0, 0})};
    check = checkPlacement(coveredItemBoard, {-1, -1});
    CHECK_EQ(applyCardPlacement(coveredItemBoard,
                                PlayableCard{goldRecord(0, {0, 0, 0, 0}, emptyCorners,
                                                        GoldScoringMode::PerItem, 1, CornerContent::Quill)},
                                CardSide::Front, {-1, -1}, check.coveredCorners), 1);

    // Covered-corner gold counts empty corners of both covered cards.
    const GoldCardRecord cornerGold =
        goldRecord(0, {0, 0, 0, 0}, emptyCorners, GoldScoringMode::PerCoveredCorner, 2);
    Board cornerBoard{placed(BoardCard{startingCard()}, {0, 0}),
                      placed(BoardCard{startingCard()}, {1, 1}),
                      placed(BoardCard{startingCard()}, {-1, 1})};
    check = checkPlacement(cornerBoard, {0, 2});
    CHECK_EQ(check.coveredCorners.size(), std::size_t{2});
    CHECK_EQ(applyCardPlacement(cornerBoard, PlayableCard{cornerGold}, CardSide::Front, {0, 2},
                                check.coveredCorners), 4);

    // Gold card back scores zero.
    Board backGoldBoard{placed(BoardCard{startingCard()}, {0, 0})};
    check = checkPlacement(backGoldBoard, {1, 1});
    CHECK_EQ(applyCardPlacement(backGoldBoard, PlayableCard{itemGold}, CardSide::Back, {1, 1},
                                check.coveredCorners), 0);

    // Official solo scoring for Tybor: only gold cards score, at printed value.
    Board tyborResourceBoard{placed(BoardCard{startingCard()}, {0, 0})};
    check = checkPlacement(tyborResourceBoard, {1, 1});
    CHECK_EQ(applyCardPlacement(tyborResourceBoard, PlayableCard{resourceCard(1)}, CardSide::Front,
                                {1, 1}, check.coveredCorners, PlacementScoring::TyborSolo), 0);

    Board tyborGoldBoard{placed(BoardCard{startingCard()}, {0, 0})};
    check = checkPlacement(tyborGoldBoard, {1, 1});
    CHECK_EQ(applyCardPlacement(tyborGoldBoard, PlayableCard{fixedGold}, CardSide::Front, {1, 1},
                                check.coveredCorners, PlacementScoring::TyborSolo), 3);

    Board tyborDynamicBoard{placed(BoardCard{startingCard(twoQuills)}, {0, 0})};
    check = checkPlacement(tyborDynamicBoard, {1, 1});
    CHECK_EQ(applyCardPlacement(tyborDynamicBoard, PlayableCard{itemGold}, CardSide::Front, {1, 1},
                                check.coveredCorners, PlacementScoring::TyborSolo), 0);

    Board tyborCornerBoard{placed(BoardCard{startingCard()}, {0, 0}),
                           placed(BoardCard{startingCard()}, {1, 1}),
                           placed(BoardCard{startingCard()}, {-1, 1})};
    check = checkPlacement(tyborCornerBoard, {0, 2});
    CHECK_EQ(applyCardPlacement(tyborCornerBoard, PlayableCard{cornerGold}, CardSide::Front,
                                {0, 2}, check.coveredCorners, PlacementScoring::TyborSolo), 0);

    // placeHandCard removes the card and updates the running score.
    PlayerTurnState player;
    player.board.push_back(placed(BoardCard{startingCard()}, {0, 0}));
    player.hand.push_back(PlayableCard{resourceCard(1)});
    const auto handCheck = checkPlacement(player.board, {1, 1});
    CHECK_EQ(placeHandCard(player, 0, CardSide::Front, {1, 1}, handCheck.coveredCorners), 1);
    CHECK(player.hand.empty());
    CHECK_EQ(player.score, 1);
}
