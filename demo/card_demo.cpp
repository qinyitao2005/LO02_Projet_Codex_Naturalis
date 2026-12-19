#include "cards/card_generator.h"

#include <array>
#include <cstddef>
#include <iostream>
#include <random>
#include <variant>

int main() {
    std::mt19937 rng(261129);
    const auto startingCards = generateStartingCards(rng);
    const auto resourceCards = generateResourceCards(rng);
    const auto goldCards = generateGoldCards(rng);
    const auto objectiveCards = generateObjectiveCards();

    const auto name = [](auto content) {
        return cornerContentNames.at(static_cast<std::size_t>(content));
    };
    const auto printFront = [&](const Card& card) {
        const auto& front = card.getFront();
        for (const auto corner : std::array{front.front1, front.front2, front.front3, front.front4}) {
            std::cout << " [" << name(corner) << ']';
        }
        std::cout << '\n';
    };

    std::cout << "Cards: " << startingCards.size() << " starting, " << resourceCards.size()
              << " resource, " << goldCards.size() << " gold, " << objectiveCards.size()
              << " objective\n\n";

    const auto& starting = startingCards.front();
    std::cout << "Starting front (top left, top right, bottom right, bottom left):";
    printFront(starting);
    std::cout << "Starting back center:";
    for (const auto kingdom : starting.getBack().centralResources) {
        std::cout << ' ' << name(kingdom);
    }
    std::cout << '\n';

    // The first kingdom starts with seven 0-point cards, then three 1-point cards.
    const auto& resource = resourceCards.at(7);
    std::cout << "Resource front (" << resource.getFrontPoints() << " pt):";
    printFront(resource);

    // The first kingdom's gold cards are grouped by scoring mode.
    const auto& fixedGold = goldCards.at(0).card;
    const auto& itemGold = goldCards.at(4);
    const auto& coveredCornerGold = goldCards.at(7);
    std::cout << "Gold scoring: " << fixedGold.getFrontPoints() << " fixed pts, "
              << itemGold.pointsPerUnit.value() << " pt per " << name(itemGold.scoringItem.value())
              << ", " << coveredCornerGold.pointsPerUnit.value() << " pts per covered corner\n";

    // The diagonal and bent objectives begin at indices 8 and 12.
    for (const auto* objective : std::array{&objectiveCards.at(8), &objectiveCards.at(12)}) {
        const auto& pattern = std::get<ThreeCardPattern>(objective->getCondition());
        std::cout << "Pattern objective (" << objective->getPointsPerGroup() << " pts per group):";
        for (const auto& position : pattern.positions) {
            std::cout << " (" << position.dx << ',' << position.dy << ")=" << name(position.kingdom);
        }
        std::cout << '\n';
    }
}
