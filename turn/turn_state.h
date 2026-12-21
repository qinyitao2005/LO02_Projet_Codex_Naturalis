#ifndef CODEX_TURN_STATE_H
#define CODEX_TURN_STATE_H

#include "cards/card_generator.h"

#include <array>
#include <cstddef>
#include <optional>
#include <variant>
#include <vector>

namespace codex {

using PlayableCard = std::variant<ResourceCard, GoldCardRecord>;
using BoardCard = std::variant<StartingCard, ResourceCard, GoldCardRecord>;
using Hand = std::vector<PlayableCard>;
inline constexpr std::size_t maxHandSize = 3;

// Slots 1 and 2 are for resource cards. Slots 3 and 4 are for gold cards.
using DrawCandidates = std::array<std::optional<PlayableCard>, 4>;

enum class CardSide { Front, Back };
enum class CardCorner : std::size_t { TopLeft, TopRight, BottomRight, BottomLeft };

// Tybor's solo variant only awards printed points for gold cards.
enum class PlacementScoring { Standard, TyborSolo };

struct BoardPosition {
    int x;
    int y; // Increases down the board.
};

inline constexpr std::array<BoardPosition, 4> cornerOffsets{{{-1, -1}, {1, -1}, {1, 1}, {-1, 1}}};

struct PlacedCard {
    BoardCard card;
    BoardPosition position;
    CardSide side;
    std::array<bool, 4> covered{};

    [[nodiscard]] const Card& baseCard() const;
    [[nodiscard]] std::array<CornerContent, 4> corners() const;
};

using Board = std::vector<PlacedCard>;

struct CoveredCorner {
    std::size_t cardIndex;
    CardCorner corner;
};

struct PlayerTurnState {
    Hand hand;
    Board board;
    int score = 0;
};

} // namespace codex

#endif
