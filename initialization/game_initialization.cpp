#include "gui/game_snapshot.h"

#include "game_initialization.h"

#include "Tybor_Kwelein/tybor_turn.h"
#include "display/display_objective_cards.h"
#include "display/display_starting_card.h"

#include <algorithm>
#include <istream>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string_view>
#include <utility>

namespace codex {
namespace {

template <typename CardType>
CardType takeTopCard(std::vector<CardType>& deck) {
    auto card = std::move(deck.back());
    deck.pop_back();
    return card;
}

PlayerTurnState dealStartingTurn(CardDecks& decks, StartingCard startingCard, CardSide side) {
    PlayerTurnState turn;
    turn.board.push_back({std::move(startingCard), {0, 0}, side});
    turn.hand.push_back(takeTopCard(decks.resource));
    turn.hand.push_back(takeTopCard(decks.resource));
    turn.hand.push_back(takeTopCard(decks.gold));
    return turn;
}

bool waitForEnter(std::istream& input, std::ostream& output, std::string_view prompt) {
    output << prompt << std::flush;
    std::string line;
    return static_cast<bool>(std::getline(input, line));
}

std::optional<int> readSelection(std::istream& input, std::ostream& output,
                                 std::string_view prompt) {
    while (true) {
        output << prompt << std::flush;
        std::string line;
        if (!std::getline(input, line)) {
            return std::nullopt;
        }

        std::istringstream response(line);
        int choice = 0;
        char extra = '\0';
        if ((response >> choice) && (choice == 1 || choice == 2) && !(response >> extra)) {
            return choice;
        }
        output << u8"Enter 1 or 2. 请输入 1 或 2。\n";
    }
}

void clearPrivateView(std::ostream& output) {
    // Erase the visible screen and saved lines, then move the cursor to the top.
    output << "\x1b[2J\x1b[3J\x1b[H" << std::flush;
}

} // namespace

std::optional<GameState> initializeGame(const GameSetup& setup, CardDecks decks, std::mt19937& rng,
                                        std::istream& input, std::ostream& output) {
    const auto humanCount = setup.playerNames.size();
    const bool solo = setup.mode == GameMode::Solo;
    const auto seatCount = humanCount + solo;
    if (humanCount == 0 || seatCount > 4) {
        throw std::invalid_argument(u8"Game initialization requires 1 to 4 players. 游戏初始化需要 1 到 4 位玩家。");
    }
    if (solo && humanCount != 1) {
        throw std::invalid_argument(u8"Solo mode needs one human player. 单人模式需要一位真人玩家。");
    }
    if (decks.starting.size() < seatCount || decks.objective.size() < humanCount * 2 + commonObjectiveCount) {
        throw std::invalid_argument(u8"Not enough starting or objective cards. 起始牌或目标牌数量不足。");
    }
    if (decks.resource.size() < 2 * seatCount + 2 || decks.gold.size() < seatCount + 2) {
        throw std::invalid_argument(u8"Not enough resource or gold cards. 资源牌或黄金牌数量不足。");
    }

    std::shuffle(decks.objective.begin(), decks.objective.end(), rng);
    std::shuffle(decks.starting.begin(), decks.starting.end(), rng);
    std::shuffle(decks.resource.begin(), decks.resource.end(), rng);
    std::shuffle(decks.gold.begin(), decks.gold.end(), rng);

    std::vector<InitializedPlayer> players;
    players.reserve(seatCount);
    for (const auto& name : setup.playerNames) {
        if (monitor::observer) monitor::observer->setup(setup.mode, name);
        const auto handoff = "\nPass the terminal to " + name + u8". 请把终端交给 " + name + u8"。\n";
        if (!waitForEnter(input, output, handoff + u8"Press Enter when ready. 准备好后按 Enter。\n")) {
            return std::nullopt;
        }

        output << "Secret objectives for " << name << u8" | " << name << u8" 的个人目标\n";
        std::array choices{takeTopCard(decks.objective), takeTopCard(decks.objective)};
        if (auto* view = monitor::observer) {
            view->frame.choices.assign(choices.begin(), choices.end());
            view->send(monitor::Stage::Objectives);
        }
        displayObjectiveCards(choices, output);
        const auto objectiveChoice = readSelection(input, output,
                                                   u8"Keep objective 1 or 2: 请选择保留目标牌 1 或 2： ");
        clearPrivateView(output);
        if (!objectiveChoice) {
            return std::nullopt;
        }
        auto secretObjective = std::move(choices[*objectiveChoice - 1]);

        auto startingCard = takeTopCard(decks.starting);
        output << "Starting card for " << name << u8" | " << name << u8" 的起始牌\n";
        if (auto* view = monitor::observer) {
            view->frame.choices.clear();
            view->frame.secret = secretObjective;
            view->frame.starter = startingCard;
            view->send(monitor::Stage::Start);
        }
        displayStartingCard(startingCard, output);
        const auto sideChoice = readSelection(input, output,
                                               u8"Choose side (1=front, 2=back): 选择朝向（1=正面，2=背面）： ");
        if (!sideChoice) {
            return std::nullopt;
        }
        const auto side = *sideChoice == 1 ? CardSide::Front : CardSide::Back;

        players.push_back({name, std::move(secretObjective),
                           dealStartingTurn(decks, std::move(startingCard), side)});
    }

    if (solo) {
        players.push_back({tybor::name, std::nullopt,
                           dealStartingTurn(decks, takeTopCard(decks.starting), tybor::startingSide),
                           PlayerControl::Computer});
    }

    std::array commonObjectives{takeTopCard(decks.objective), takeTopCard(decks.objective)};
    output << u8"\nCommon objectives 公共目标\n";
    if (auto* view = monitor::observer) {
        view->frame = monitor::Snapshot{};
        view->frame.mode = setup.mode;
        view->frame.goals.assign(commonObjectives.begin(), commonObjectives.end());
        view->send(monitor::Stage::Common);
    }
    displayObjectiveCards(commonObjectives, output);
    output << u8"Please record the objectives. 请大家记录\n";
    if (!waitForEnter(input, output, u8"Press Enter to continue. 按 Enter 继续。\n")) {
        return std::nullopt;
    }

    GameState game{setup.mode, std::move(players), std::move(commonObjectives), std::move(decks)};
    game.finalRoundScore = setup.finalRoundScore;
    refillDrawCandidates(game);
    return game;
}

void refillDrawCandidates(GameState& game) {
    for (std::size_t index = 0; index < game.drawCandidates.size(); ++index) {
        auto& slot = game.drawCandidates[index];
        if (slot) {
            continue;
        }
        if (index < resourceDrawSlotCount) {
            if (!game.decks.resource.empty()) {
                slot.emplace(takeTopCard(game.decks.resource));
            }
        } else if (!game.decks.gold.empty()) {
            slot.emplace(takeTopCard(game.decks.gold));
        }
    }
}

} // namespace codex
