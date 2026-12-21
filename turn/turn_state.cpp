#include "turn_state.h"

#include <type_traits>

namespace codex {

const Card& PlacedCard::baseCard() const {
    return std::visit([](const auto& value) -> const Card& {
        if constexpr (std::is_same_v<std::decay_t<decltype(value)>, GoldCardRecord>) {
            return value.card;
        } else {
            return value;
        }
    }, card);
}

std::array<CornerContent, 4> PlacedCard::corners() const {
    const auto& faceCard = baseCard();
    if (side == CardSide::Front) {
        const auto& front = faceCard.getFront();
        return {front.front1, front.front2, front.front3, front.front4};
    }
    const auto& back = faceCard.getBack();
    return {back.back1, back.back2, back.back3, back.back4};
}

} // namespace codex
