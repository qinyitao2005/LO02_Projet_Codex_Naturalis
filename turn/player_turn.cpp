#include "gui/game_snapshot.h"

#include "player_turn.h"

#include "board_symbols.h"
#include "card_actions.h"
#include "check_placement.h"
#include "display_board_preview.h"
#include "display_draw_candidates.h"
#include "display_hand.h"
#include "display/card_panel.h"
#include "game/game_state.h"
#include "scan_legal_positions.h"

#include <algorithm>
#include <array>
#include <charconv>
#include <istream>
#include <limits>
#include <optional>
#include <ostream>
#include <string>
#include <string_view>
#include <vector>

namespace codex {
namespace {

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
    const auto missing = missingGoldResources(card, side, counts);
    bool sufficient = true;
    for (std::size_t resource = 0; resource < missing.size(); ++resource) {
        if (missing[resource] > 0) {
            if (sufficient) {
                output << u8"Missing resources for this gold card. 黄金牌正面还缺少";
                sufficient = false;
            }
            output << " | ";
            printSymbolCount(firstResource + resource, missing[resource], output);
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

std::optional<std::size_t> chooseDrawSlot(const DrawCandidates& candidates,
                                         std::istream& input, std::ostream& output) {
    while (true) {
        const auto choice = readChoice(input, output, u8"Draw which card (1-4)? 要抽哪一张（1-4）？ ",
                                       1, candidates.size());
        if (!choice) {
            return std::nullopt;
        }
        if (candidates[*choice - 1]) {
            return *choice - 1;
        }
        output << u8"That slot is empty. Choose another. 该位置没有牌，请另选一张。\n";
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

} // namespace

HumanAgent::HumanAgent(std::istream& input, std::ostream& output)
    : input_(input), output_(output) {}

AgentDecision HumanAgent::decide(const GameState& state, std::size_t seat) {
    const auto& player = state.players.at(seat).turn;
    const auto counts = countVisibleSymbols(player.board);
    showResources(counts, output_);
    const auto options = scanLegalPositions(player.board);
    if (options.legal.empty()) {
        return AgentDecision::stop(TurnResult::NoLegalPlacement);
    }

    std::optional<std::size_t> drawSlot;
    if (player.hand.size() < maxHandSize) {
        displayDrawCandidates(state.drawCandidates, output_);
        const bool canDraw = std::any_of(state.drawCandidates.begin(), state.drawCandidates.end(),
                                         [](const auto& slot) { return slot.has_value(); });
        if (!canDraw) {
            output_ << u8"There are no cards to draw. 当前无牌可抽。\n";
            if (player.hand.empty()) {
                return AgentDecision::stop(TurnResult::NoCardAvailable);
            }
        } else {
            bool shouldDraw = true;
            if (player.hand.empty()) {
                output_ << u8"Your hand is empty. Draw a card to play. 当前没有手牌，必须先抽一张。\n";
            } else {
                const auto choice = readYesNo(
                    input_, output_, u8"Draw a card this turn (y/n)? 本轮要抽牌吗（y/n）？ ");
                if (!choice) {
                    return AgentDecision::stop(TurnResult::InputClosed);
                }
                shouldDraw = *choice;
            }
            if (shouldDraw) {
                drawSlot = chooseDrawSlot(state.drawCandidates, input_, output_);
                if (!drawSlot) {
                    return AgentDecision::stop(TurnResult::InputClosed);
                }
            }
        }
    }

    Hand hand = player.hand;
    if (drawSlot) {
        hand.push_back(*state.drawCandidates[*drawSlot]);
    }

    while (true) {
        if (auto* view = monitor::observer)
            view->choose(monitor::Stage::HandChoice, hand, drawSlot);
        displayHand(hand, output_);
        const auto cardChoice = readChoice(input_, output_, u8"Play which card? 要打出哪张手牌？ ",
                                           1, hand.size());
        if (!cardChoice) {
            return AgentDecision::stop(TurnResult::InputClosed);
        }
        const std::size_t cardIndex = *cardChoice - 1;

        while (true) {
            if (auto* view = monitor::observer)
                view->choose(monitor::Stage::Side, hand, drawSlot, cardIndex);
            const auto sideChoice = readChoice(input_, output_,
                                               u8"Choose side (1=front, 2=back, 0=change card): "
                                               u8"选择朝向（1=正面，2=背面，0=换牌）： ",
                                               0, 2);
            if (!sideChoice) {
                return AgentDecision::stop(TurnResult::InputClosed);
            }
            if (*sideChoice == 0) {
                break;
            }

            const auto side = *sideChoice == 1 ? CardSide::Front : CardSide::Back;
            if (!meetsPlacementRequirements(hand[cardIndex], side, counts, output_)) {
                continue;
            }

            while (true) {
                if (auto* view = monitor::observer)
                    view->choose(monitor::Stage::Positions, hand, drawSlot, cardIndex, side, options.legal);
                displayBoardPreview(player.board, options, output_);
                const auto positionChoice = readChoice(
                    input_, output_, u8"Choose a position (0=change side): 选择落点（0=重选朝向）： ",
                    0, options.legal.size());
                if (!positionChoice) {
                    return AgentDecision::stop(TurnResult::InputClosed);
                }
                if (*positionChoice == 0) {
                    break;
                }

                const auto position = options.legal[*positionChoice - 1];
                const auto check = checkPlacement(player.board, position);
                if (auto* view = monitor::observer)
                    view->choose(monitor::Stage::Confirm, hand, drawSlot, cardIndex, side,
                                 options.legal, *positionChoice - 1);
                showCoveredCorners(player.board, check.coveredCorners, output_);
                const auto confirmed = readYesNo(
                    input_, output_,
                    u8"Place the card here (y/n)? 还要放在这里吗（y=放置，n=重选落点）？ ");
                if (!confirmed) {
                    return AgentDecision::stop(TurnResult::InputClosed);
                }
                if (!*confirmed) {
                    continue;
                }
                // Leave the next Enter key for the terminal handoff prompt.
                input_.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
                return AgentDecision::play(TurnAction{drawSlot, cardIndex, side, position});
            }
        }
    }
}

} // namespace codex
