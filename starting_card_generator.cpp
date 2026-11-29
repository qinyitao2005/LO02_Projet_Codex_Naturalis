#include "card_generator.h"

#include <algorithm>
#include <array>
#include <cstddef>

std::vector<StartingCard> generateStartingCards(std::mt19937& rng) {
    constexpr std::array kingdoms{Kingdom::Plant, Kingdom::Animal, Kingdom::Fungus, Kingdom::Insect};
    constexpr std::array frontKingdoms{
        CornerContent::Plant, CornerContent::Animal, CornerContent::Fungus, CornerContent::Insect
    };

    std::vector<StartingCard> cards;
    cards.reserve(6);

    for (std::size_t first = 0; first < kingdoms.size(); ++first) {
        for (std::size_t second = first + 1; second < kingdoms.size(); ++second) {
            auto front = frontKingdoms;
            std::shuffle(front.begin(), front.end(), rng);

            std::array<CornerContent, 4> back{};
            std::size_t cornerIndex = 0;
            for (std::size_t i = 0; i < kingdoms.size(); ++i) {
                if (i != first && i != second) {
                    back[cornerIndex++] = static_cast<CornerContent>(kingdoms[i]);
                }
            }
            std::shuffle(back.begin(), back.end(), rng);

            cards.emplace_back(
                CardFront{front[0], front[1], front[2], front[3]},
                CardBack{back[0], back[1], back[2], back[3], {kingdoms[first], kingdoms[second]}}
            );
        }
    }
    return cards;
}
