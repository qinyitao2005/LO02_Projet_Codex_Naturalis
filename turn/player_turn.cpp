#include "player_turn.h"

#include "board_symbols.h"
#include "check_placement.h"
#include "display_board_preview.h"
#include "display_draw_candidates.h"
#include "display_hand.h"
#include "display/card_panel.h"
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

namespace {

constexpr std::size_t maxHandSize = 3;
constexpr auto firstResource = static_cast<std::size_t>(CornerContent::Plant);
constexpr auto firstItem = static_cast<std::size_t>(CornerContent::Quill);
constexpr auto lastItem = static_cast<std::size_t>(CornerContent::Manuscript);

void printSymbolCount(std::size_t symbol, int count, std::ostream& output) {
    output << cornerContentNames[symbol] << ' ' << display::chineseCornerNames[symbol] << ' ' << count;
}

void showResources(const SymbolCounts& counts, std::ostream& output) {
    output << u8"Resources 当前资源";
    for (auto symbol = firstResource; symbol < firstItem; ++symbol) {
        output << " | ";
        printSymbolCount(symbol, counts[symbol], output);
    }
    output << u8"\nItems 当前道具";
    for (auto symbol = firstItem; symbol <= lastItem; ++symbol) {
        output << " | ";
        printSymbolCount(symbol, counts[symbol], output);
    }
    output << '\n';
}

bool meetsPlacementRequirements(const PlayableCard& card, CardSide side,
                                const SymbolCounts& counts, std::ostream& output) {
    const auto* gold = std::get_if<GoldCardRecord>(&card);
    if (!gold || side == CardSide::Back) {
        return true;
    }

    const auto& required = gold->card.getFrontConditions();
    bool sufficient = true;
    for (std::size_t resource = 0; resource < required.size(); ++resource) {
        const auto symbol = firstResource + resource;
        const int missing = required[resource] - counts[symbol];
        if (missing > 0) {
            if (sufficient) {
                output << u8"Missing resources for this gold card. 黄金牌正面还缺少";
                sufficient = false;
            }
            output << " | ";
            printSymbolCount(symbol, missing, output);
        }
    }
    if (!sufficient) {
        output << u8"\nChoose the back or change cards. 请换背面或换牌。\n";
    }
    return sufficient;
}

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
        output << "Choose a number from " << first << " to " << last
               << u8". 请输入 " << first << u8" 到 " << last << u8" 之间的数字。\n";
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
        output << u8"Enter y or n. 请输入 y 或 n。\n";
    }
}

bool drawCard(Hand& hand, DrawCandidates& candidates, std::istream& input,
              std::ostream& output) {
    while (true) {
        const auto choice = readChoice(input, output, u8"Draw which card (1-4)? 要抽哪一张（1-4）？ ", 1,
                                       candidates.size());
        if (!choice) {
            return false;
        }
        auto& slot = candidates[*choice - 1];
        if (!slot) {
            output << u8"That slot is empty. Choose another. 该位置没有牌，请另选一张。\n";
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
    constexpr std::array<std::string_view, 4> chineseCorners{
        u8"左上", u8"右上", u8"右下", u8"左下"
    };
    SymbolCounts losses{};
    for (const auto& covered : coveredCorners) {
        const auto& existing = board.at(covered.cardIndex);
        const auto corner = static_cast<std::size_t>(covered.corner);
        const auto content = static_cast<std::size_t>(existing.corners().at(corner));
        output << "Covers card " << covered.cardIndex + 1 << " at (" << existing.position.x
               << ", " << existing.position.y << "), " << cornerNames.at(corner) << " corner ["
               << cornerContentNames.at(content) << u8"]. 会盖住 (" << existing.position.x
               << ", " << existing.position.y << u8") 处第 " << covered.cardIndex + 1
               << u8" 张牌的" << chineseCorners.at(corner) << u8"角［"
               << display::chineseCornerNames.at(content) << u8"］。\n";
        ++losses[content];
    }
    output << u8"Lost from covered corners 被覆盖而失去";
    bool anyLoss = false;
    for (auto symbol = firstResource; symbol <= lastItem; ++symbol) {
        if (losses[symbol] > 0) {
            output << " | ";
            printSymbolCount(symbol, losses[symbol], output);
            anyLoss = true;
        }
    }
    if (!anyLoss) {
        output << u8" | None 无";
    }
    output << '\n';
}

enum class PlacementResult { Placed, ChooseHandCard, InputClosed };

PlacementResult playSelectedCard(PlayerTurnState& player, std::size_t cardIndex,
                                 const PlacementOptions& options, const SymbolCounts& counts,
                                 std::istream& input, std::ostream& output) {
    const auto& card = player.hand[cardIndex];
    while (true) {
        const auto sideChoice = readChoice(input, output,
                                           u8"Choose side (1=front, 2=back, 0=change card): "
                                           u8"选择朝向（1=正面，2=背面，0=换牌）： ",
                                           0, 2);
        if (!sideChoice) {
            return PlacementResult::InputClosed;
        }
        if (*sideChoice == 0) {
            return PlacementResult::ChooseHandCard;
        }

        const auto side = *sideChoice == 1 ? CardSide::Front : CardSide::Back;
        if (!meetsPlacementRequirements(card, side, counts, output)) {
            continue;
        }

        while (true) {
            displayBoardPreview(player.board, options, output);
            const auto choice = readChoice(input, output,
                                           u8"Choose a position (0=change side): 选择落点（0=重选朝向）： ", 0,
                                           options.legal.size());
            if (!choice) {
                return PlacementResult::InputClosed;
            }
            if (*choice == 0) {
                break;
            }

            const auto position = options.legal[*choice - 1];
            const auto check = checkPlacement(player.board, position);
            showCoveredCorners(player.board, check.coveredCorners, output);
            const auto confirmed = readYesNo(input, output,
                                             u8"Place the card here (y/n)? 还要放在这里吗（y=放置，n=重选落点）？ ");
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
            const int previousScore = player.score;
            recordPlacementScore(player.score, player.board, player.board.back(), check.coveredCorners);
            output << u8"Card placed. 已放牌。\n";
            output << "Scored " << player.score - previousScore << " points, total " << player.score
                   << u8". 本次得 " << player.score - previousScore << u8" 分，累计 " << player.score << u8" 分。\n";
            return PlacementResult::Placed;
        }
    }
}

} // namespace

TurnResult playPlayerTurn(PlayerTurnState& player, DrawCandidates& candidates,
                         std::istream& input, std::ostream& output) {
    const auto counts = countVisibleSymbols(player.board);
    showResources(counts, output);
    const auto options = scanLegalPositions(player.board);
    if (options.legal.empty()) {
        displayBoardPreview(player.board, options, output);
        output << u8"No legal positions. 当前棋盘没有合法落点。\n";
        return TurnResult::NoLegalPlacement;
    }

    if (player.hand.size() < maxHandSize) {
        displayDrawCandidates(candidates, output);
        const bool canDraw = std::any_of(candidates.begin(), candidates.end(),
                                         [](const auto& slot) { return slot.has_value(); });
        if (!canDraw) {
            output << u8"There are no cards to draw. 当前无牌可抽。\n";
            if (player.hand.empty()) {
                return TurnResult::NoCardAvailable;
            }
        } else {
            bool shouldDraw = true;
            if (player.hand.empty()) {
                output << u8"Your hand is empty. Draw a card to play. 当前没有手牌，必须先抽一张。\n";
            } else {
                const auto choice = readYesNo(input, output, u8"Draw a card this turn (y/n)? 本轮要抽牌吗（y/n）？ ");
                if (!choice) {
                    return TurnResult::InputClosed;
                }
                shouldDraw = *choice;
            }
            if (shouldDraw && !drawCard(player.hand, candidates, input, output)) {
                return TurnResult::InputClosed;
            }
        }
    }

    while (true) {
        displayHand(player.hand, output);
        const auto cardChoice = readChoice(input, output, u8"Play which card? 要打出哪张手牌？ ",
                                           1, player.hand.size());
        if (!cardChoice) {
            return TurnResult::InputClosed;
        }

        switch (playSelectedCard(player, *cardChoice - 1, options, counts, input, output)) {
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
