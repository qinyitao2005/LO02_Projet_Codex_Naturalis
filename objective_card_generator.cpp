#include "card.h"

#include <array>
#include <cstddef>

std::vector<ObjectiveCard> generateObjectiveCards() {
    constexpr std::array kingdoms{Kingdom::Plant, Kingdom::Animal, Kingdom::Fungus, Kingdom::Insect};
    constexpr std::array items{CornerContent::Quill, CornerContent::Inkwell, CornerContent::Manuscript};

    std::vector<ObjectiveCard> cards;
    cards.reserve(16);

    for (const auto kingdom : kingdoms) {
        cards.emplace_back(2, ThreeSameResources{kingdom});
    }
    for (const auto item : items) {
        cards.emplace_back(2, TwoSameItems{item});
    }
    cards.emplace_back(3, OneOfEachItem{});

    for (std::size_t i = 0; i < kingdoms.size(); ++i) {
        const auto primary = kingdoms[i];
        const auto next = kingdoms[(i + 1) % kingdoms.size()];
        cards.emplace_back(2, ThreeCardPattern{std::array{
            ObjectivePatternPosition{0, 0, primary},
            ObjectivePatternPosition{1, 1, next},
            ObjectivePatternPosition{2, 2, primary}
        }});
    }
    for (std::size_t i = 0; i < kingdoms.size(); ++i) {
        const auto primary = kingdoms[i];
        const auto previous = kingdoms[(i + kingdoms.size() - 1) % kingdoms.size()];
        cards.emplace_back(3, ThreeCardPattern{std::array{
            ObjectivePatternPosition{0, 0, primary},
            ObjectivePatternPosition{1, 1, primary},
            ObjectivePatternPosition{2, 0, previous}
        }});
    }
    return cards;
}
