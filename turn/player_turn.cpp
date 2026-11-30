#include "player_turn.h"

#include "check_placement.h"
#include "display_draw_candidates.h"
#include "display_hand.h"
#include "record_placement_score.h"
#include "scan_legal_positions.h"

#include <algorithm>
#include <charconv>
#include <istream>
#include <ostream>
#include <string>
#include <string_view>
#include <type_traits>

namespace codex {

std::array<CornerContent, 4> PlacedCard::corners() const {
    const Card& faceCard = std::visit([](const auto& value) -> const Card& {
        if constexpr (std::is_same_v<std::decay_t<decltype(value)>, GoldCardRecord>) {
            return value.card;
        } else {
            return value;
        }
    }, card);

    if (side == CardSide::Front) {
        const auto& front = faceCard.getFront();
        return {front.front1, front.front2, front.front3, front.front4};
    }
    const auto& back = faceCard.getBack();
    return {back.back1, back.back2, back.back3, back.back4};
}

namespace {

std::optional<std::size_t> readChoice(std::istream& input, std::ostream& output,
                                      std::string_view prompt, std::size_t first,
                                      std::size_t last) {
    while (true) {
        output << prompt << std::flush;
        std::string token;
        if (!(input >> token)) {
            return std::nullopt;
        }
        std::size_t choice = 0;
        const auto end = token.data() + token.size();
        const auto [parsedEnd, error] = std::from_chars(token.data(), end, choice);
        if (error == std::errc{} && parsedEnd == end && choice >= first && choice <= last) {
            return choice;
        }
        output << "Choose a number from " << first << " to " << last << ".\n";
    }
}

std::optional<bool> readYesNo(std::istream& input, std::ostream& output,
                              std::string_view prompt) {
    while (true) {
        output << prompt << std::flush;
        std::string token;
        if (!(input >> token)) {
            return std::nullopt;
        }
        if (token == "y" || token == "Y") {
            return true;
        }
        if (token == "n" || token == "N") {
            return false;
        }
        output << "Enter y or n.\n";
    }
}

bool drawCard(Hand& hand, DrawCandidates& candidates, std::istream& input,
              std::ostream& output) {
    displayDrawCandidates(candidates, output);
    if (std::none_of(candidates.begin(), candidates.end(),
                     [](const auto& slot) { return slot.has_value(); })) {
        output << "There are no cards to draw.\n";
        return true;
    }

    while (true) {
        const auto choice = readChoice(input, output, "Draw which card (1-4)? ", 1,
                                       candidates.size());
        if (!choice) {
            return false;
        }
        auto& slot = candidates[*choice - 1];
        if (!slot) {
            output << "That slot is empty. Choose another.\n";
            continue;
        }
        hand.push_back(std::move(*slot));
        slot.reset();
        return true;
    }
}

void showCoveredCorners(const Board& board, const std::vector<CoveredCorner>& coveredCorners,
                        std::ostream& output) {
    constexpr std::array<std::string_view, 4> cornerNames{
        "top left", "top right", "bottom right", "bottom left"
    };
    if (coveredCorners.empty()) {
        output << "This placement covers no existing corners.\n";
    }
    for (const auto& covered : coveredCorners) {
        const auto& existing = board.at(covered.cardIndex);
        const auto corner = static_cast<std::size_t>(covered.corner);
        const auto content = existing.corners().at(corner);
        output << "Covers card " << covered.cardIndex + 1 << " at (" << existing.position.x
               << ", " << existing.position.y << "), " << cornerNames.at(corner) << " corner ["
               << cornerContentNames.at(static_cast<std::size_t>(content)) << "].\n";
    }
}

enum class PlacementResult { Placed, ChooseHandCard, InputClosed };

PlacementResult playSelectedCard(PlayerTurnState& player, std::size_t cardIndex,
                                 std::istream& input, std::ostream& output) {
    const auto& card = player.hand[cardIndex];
    while (true) {
        const auto sideChoice = readChoice(input, output,
                                           "Choose side (1=front, 2=back, 0=choose another card): ",
                                           0, 2);
        if (!sideChoice) {
            return PlacementResult::InputClosed;
        }
        if (*sideChoice == 0) {
            return PlacementResult::ChooseHandCard;
        }

        const auto side = *sideChoice == 1 ? CardSide::Front : CardSide::Back;
        const auto positions = scanLegalPositions(player.board, card, side);
        if (positions.empty()) {
            output << "No legal positions for this side.\n";
            continue;
        }

        while (true) {
            output << "Legal positions\n";
            for (std::size_t i = 0; i < positions.size(); ++i) {
                output << '[' << i + 1 << "] (" << positions[i].x << ", " << positions[i].y << ")\n";
            }
            const auto choice = readChoice(input, output,
                                           "Choose a position (0=change side): ", 0,
                                           positions.size());
            if (!choice) {
                return PlacementResult::InputClosed;
            }
            if (*choice == 0) {
                break;
            }

            const auto position = positions[*choice - 1];
            const auto check = checkPlacement(player.board, card, side, position);
            if (!check.legal) {
                output << "That position is unavailable. Choose again.\n";
                continue;
            }

            showCoveredCorners(player.board, check.coveredCorners, output);
            const auto confirmed = readYesNo(input, output, "Place the card here (y/n)? ");
            if (!confirmed) {
                return PlacementResult::InputClosed;
            }
            if (!*confirmed) {
                continue;
            }

            auto boardCard = std::visit([](const auto& value) -> BoardCard { return value; }, card);
            player.board.push_back({std::move(boardCard), position, side});
            for (const auto& covered : check.coveredCorners) {
                player.board[covered.cardIndex].covered[static_cast<std::size_t>(covered.corner)] = true;
            }
            player.hand.erase(player.hand.begin() + static_cast<std::ptrdiff_t>(cardIndex));
            recordPlacementScore(player.score, player.board, player.board.back(), check.coveredCorners);
            output << "Card placed.\n";
            return PlacementResult::Placed;
        }
    }
}

} // namespace

TurnResult playPlayerTurn(PlayerTurnState& player, DrawCandidates& candidates,
                         std::istream& input, std::ostream& output) {
    bool shouldDraw = player.hand.empty();
    if (shouldDraw) {
        output << "Your hand is empty. Draw a card to play.\n";
    } else {
        const auto choice = readYesNo(input, output, "Draw a card this turn (y/n)? ");
        if (!choice) {
            return TurnResult::InputClosed;
        }
        shouldDraw = *choice;
    }

    if (shouldDraw && !drawCard(player.hand, candidates, input, output)) {
        return TurnResult::InputClosed;
    }

    while (true) {
        displayHand(player.hand, output);
        if (player.hand.empty()) {
            return TurnResult::NoCardAvailable;
        }
        const auto cardChoice = readChoice(input, output, "Play which card? ", 1, player.hand.size());
        if (!cardChoice) {
            return TurnResult::InputClosed;
        }

        switch (playSelectedCard(player, *cardChoice - 1, input, output)) {
        case PlacementResult::Placed:
            return TurnResult::Played;
        case PlacementResult::InputClosed:
            return TurnResult::InputClosed;
        case PlacementResult::ChooseHandCard:
            break;
        }
    }
}

} // namespace codex
