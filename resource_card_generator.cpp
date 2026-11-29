#include "card_generator.h"

#include <algorithm>
#include <array>

std::vector<ResourceCard> generateResourceCards(std::mt19937& rng) {
    constexpr std::array kingdoms{Kingdom::Plant, Kingdom::Animal, Kingdom::Fungus, Kingdom::Insect};
    constexpr std::array items{CornerContent::Quill, CornerContent::Inkwell, CornerContent::Manuscript};
    constexpr auto empty = CornerContent::Empty;
    constexpr auto dead = CornerContent::Dead;

    std::vector<ResourceCard> cards;
    cards.reserve(40);

    for (const auto kingdom : kingdoms) {
        const auto primary = static_cast<CornerContent>(kingdom);
        const CardBack back{empty, empty, empty, empty, {kingdom}};
        const auto addCard = [&](std::array<CornerContent, 4> corners, int points) {
            std::shuffle(corners.begin(), corners.end(), rng);
            cards.emplace_back(CardFront{corners[0], corners[1], corners[2], corners[3]}, back, points);
        };

        for (const auto secondary : kingdoms) {
            if (secondary != kingdom) {
                addCard({primary, static_cast<CornerContent>(secondary), empty, empty}, 0);
            }
        }
        addCard({primary, primary, empty, empty}, 0);
        for (const auto item : items) {
            addCard({primary, item, empty, dead}, 0);
        }
        for (const auto secondary : kingdoms) {
            if (secondary != kingdom) {
                addCard({primary, static_cast<CornerContent>(secondary), empty, dead}, 1);
            }
        }
    }
    return cards;
}
