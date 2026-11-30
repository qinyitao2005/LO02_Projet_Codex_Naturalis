#include "cards/card_generator.h"
#include "game_start.h"
#include "initialization/game_initialization.h"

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
    }

    ~ConsoleOutput() {
        if (originalCodePage != 0) {
            std::cout.flush();
            SetConsoleOutputCP(originalCodePage);
            SetConsoleMode(handle, originalMode);
        }
    }

private:
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD originalMode = 0;
    UINT originalCodePage = 0;
};

} // namespace
#endif

int main() {
#ifdef _WIN32
    const ConsoleOutput consoleOutput;
#endif

    std::mt19937 rng(std::random_device{}());
    CardDecks decks{
        generateStartingCards(rng),
        generateResourceCards(rng),
        generateGoldCards(rng),
        generateObjectiveCards()
    };

    const auto setup = codex::readGameSetup(std::cin, std::cout);
    if (!setup) {
        return 0;
    }

    if (setup->mode == codex::GameMode::Solo) {
        std::cout << u8"Solo mode selected. 已进入单人模式。\n";
    } else {
        std::cout << "Multiplayer mode selected (" << codex::playerCount
                  << u8" players). 已进入多人模式（" << codex::playerCount << u8" 人）。\n";
    }

    auto game = codex::initializeGame(*setup, std::move(decks), rng, std::cin, std::cout);
    if (game) {
        std::cout << u8"Demo over. 体验结束\n";
    }
    return 0;
}
