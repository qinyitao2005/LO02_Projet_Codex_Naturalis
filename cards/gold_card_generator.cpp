#include "card_generator.h"

#include <algorithm>
#include <array>
#include <cstddef>

std::vector<GoldCardRecord> generateGoldCards(std::mt19937& rng) {
    constexpr std::array kingdoms{Kingdom::Plant, Kingdom::Animal, Kingdom::Fungus, Kingdom::Insect};
    constexpr std::array items{CornerContent::Quill, CornerContent::Inkwell, CornerContent::Manuscript};
    constexpr std::array fixedScores{2, 3, 3, 4};
    constexpr auto empty = CornerContent::Empty;
    constexpr auto dead = CornerContent::Dead;

    std::vector<GoldCardRecord> cards;
    cards.reserve(40);

    for (const auto kingdom : kingdoms) {
        std::array<Kingdom, 3> secondaryKingdoms{};
        std::size_t secondaryIndex = 0;
        for (const auto secondary : kingdoms) {
            if (secondary != kingdom) {
                secondaryKingdoms[secondaryIndex++] = secondary;
            }
        }

        const auto primary = static_cast<CornerContent>(kingdom);
        const std::array plainCorners{primary, empty, empty, dead};
        const CardBack back{empty, empty, empty, empty, {kingdom}};
        const auto makeCard = [&](std::array<CornerContent, 4> corners, int fixedPoints,
                                  int requiredPrimary, Kingdom secondary) {
            std::shuffle(corners.begin(), corners.end(), rng);
            std::array<int, 4> conditions{};
            conditions[static_cast<std::size_t>(kingdom) - 1] = requiredPrimary;
            conditions[static_cast<std::size_t>(secondary) - 1] = 1;
            return GoldCard(CardFront{corners[0], corners[1], corners[2], corners[3]},
                            back, fixedPoints, conditions);
        };

        // Sample two distinct secondary kingdoms for the two 3-point cards.
        std::shuffle(secondaryKingdoms.begin(), secondaryKingdoms.end(), rng);
        std::uniform_int_distribution<std::size_t> chooseSecondary(0, secondaryKingdoms.size() - 1);
        const std::array fixedSecondaries{
            secondaryKingdoms[chooseSecondary(rng)], secondaryKingdoms[0], secondaryKingdoms[1],
            secondaryKingdoms[chooseSecondary(rng)]
        };
        for (std::size_t i = 0; i < fixedScores.size(); ++i) {
            const int points = fixedScores[i];
            cards.push_back({makeCard(plainCorners, points, points, fixedSecondaries[i]),
                             GoldScoringMode::Fixed});
        }

        std::shuffle(secondaryKingdoms.begin(), secondaryKingdoms.end(), rng);
        for (std::size_t i = 0; i < items.size(); ++i) {
            const auto item = items[i];
            cards.push_back({makeCard({primary, item, empty, dead}, 0, 2, secondaryKingdoms[i]),
                             GoldScoringMode::PerItem, 1, item});
        }

        std::shuffle(secondaryKingdoms.begin(), secondaryKingdoms.end(), rng);
        for (const auto secondary : secondaryKingdoms) {
            cards.push_back({makeCard(plainCorners, 0, 3, secondary),
                             GoldScoringMode::PerCoveredCorner, 2});
        }
    }
    return cards;
}
