#include "cards/card_generator.h"
#include "controller/game_controller.h"
#include "game/agent_factory.h"
#include "initialization/game_initialization.h"
#include "initialization/game_start.h"
#include "scoring/final_score.h"

#include <iostream>
#include <random>
#include <utility>

#ifdef _WIN32
#include <windows.h>

namespace {

class ConsoleOutput {
public:
    ConsoleOutput() {
        if (GetConsoleMode(handle, &originalMode)) {
            originalCodePage = GetConsoleOutputCP();
            SetConsoleMode(handle, originalMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
            SetConsoleOutputCP(CP_UTF8);
        }
        originalInputCodePage = GetConsoleCP();
        if (originalInputCodePage != 0) {
            SetConsoleCP(CP_UTF8);
        }
    }

    ~ConsoleOutput() {
        if (originalCodePage != 0) {
            std::cout.flush();
            SetConsoleOutputCP(originalCodePage);
            SetConsoleMode(handle, originalMode);
        }
        if (originalInputCodePage != 0) {
            SetConsoleCP(originalInputCodePage);
        }
    }

private:
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD originalMode = 0;
    UINT originalCodePage = 0;
    UINT originalInputCodePage = 0;
};

} // namespace
#endif

#ifdef CODEX_GUI
#include "gui/game_snapshot.h"
namespace codex::monitor { int runWindow(int (*play)()); }
#endif

#ifdef CODEX_RECORDING
#include "recording/controller.h"
#endif

static int playSession(std::mt19937& rng, std::istream& input, std::ostream& output) {
    CardDecks decks{
        generateStartingCards(rng),
        generateResourceCards(rng),
        generateGoldCards(rng),
        generateObjectiveCards()
    };

    const auto setup = codex::readGameSetup(input, output);
    if (!setup) {
        output << u8"\nInput ended before setup was complete. 输入已结束，未开始游戏。\n";
        return 0;
    }

    if (setup->mode == codex::GameMode::Solo) {
        output << u8"Solo mode selected. 已进入单人模式。\n";
    } else {
        const auto playerCount = setup->playerNames.size();
        output << "Multiplayer mode selected (" << playerCount
                  << u8" players). 已进入多人模式（" << playerCount << u8" 人）。\n";
    }

    auto game = codex::initializeGame(*setup, std::move(decks), rng, input, output);
    if (!game) {
        output << u8"\nInput ended during setup. 初始化过程中输入结束，游戏未开始。\n";
        return 0;
    }

    const auto agents = codex::makeDefaultAgents(*game, input, output);
    const auto endReason = codex::playGame(*game, agents, input, output);

    if (endReason != codex::GameEndReason::ReadyForFinalScore) {
        output << u8"\nInput ended before the game finished. 输入已结束，游戏未完成。\n";
        return 0;
    }

    output << u8"\n======== Game over 游戏结束 ===========\n"
              << u8"Calculating scores 分数统计中........\n" << std::flush;
    const auto result = codex::calculateFinalScore(*game);
    output << u8"======== Scoring complete 分数统计结束 =======\n";
    if (result) {
#ifdef CODEX_GUI
        if (auto* view = codex::monitor::observer) {
            view->frame = codex::monitor::Snapshot{};
            view->frame.mode = game->mode;
            view->frame.results = *result;
            view->send(codex::monitor::Stage::Results);
        }
#endif
        codex::announceWinner(*result, output);
    }
    return 0;
}

static int runConsole() {
#ifdef _WIN32
    const ConsoleOutput consoleOutput;
#endif
#ifdef CODEX_RECORDING
    return recording::run(playSession);
#else
    std::mt19937 rng(std::random_device{}());
    return playSession(rng, std::cin, std::cout);
#endif
}

int main() {
#ifdef CODEX_GUI
    return codex::monitor::runWindow(runConsole);
#else
    return runConsole();
#endif
}
