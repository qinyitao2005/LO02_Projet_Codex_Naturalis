#pragma once
#include "game/game_state.h"
#include "scoring/final_score.h"
#include "turn/board_symbols.h"
#include <functional>

namespace codex::monitor {

enum class Stage { Welcome, Pass, Objectives, Start, Common, Draw, HandChoice,
                   Side, Positions, Confirm, Automatic, Played, Results };

struct Score { std::string name; int points; };

// Value data only. Never copy a deck, another hand or another private goal.
struct Snapshot {
    Stage stage = Stage::Welcome;
    GameMode mode = GameMode::Solo;
    int round = 0, target = 0;
    bool triggered = false, last = false;
    std::string active;
    std::vector<Score> scores;
    Board board;
    SymbolCounts symbols{};
    Hand hand;
    DrawCandidates pool{};
    std::size_t resources = 0, gold = 0;
    std::vector<ObjectiveCard> goals, choices;
    std::optional<ObjectiveCard> secret;
    std::optional<StartingCard> starter;
    std::optional<std::size_t> selected, preview;
    CardSide side = CardSide::Front;
    std::vector<BoardPosition> legal;
    FinalScoreResult results;
};

// Installed on the console thread only. No dependency on windowing APIs.
struct Observer {
    std::function<void(const Snapshot&)> publish;
    Snapshot frame;

    void setup(GameMode mode, const std::string& name) {
        frame = Snapshot{};
        frame.mode = mode;
        frame.active = name;
        send(Stage::Pass);
    }

    void send(Stage stage) {
        frame.stage = stage;
        publish(frame);
    }

    void update(const GameState& game, std::size_t seat, int round,
                bool triggered, bool last, Stage stage) {
        frame = Snapshot{};
        frame.mode = game.mode;
        frame.round = round;
        frame.target = game.finalRoundScore;
        frame.triggered = triggered;
        frame.last = last;
        const auto& player = game.players.at(seat);
        frame.active = player.name;
        for (const auto& p : game.players)
            frame.scores.push_back({p.name, p.turn.score});
        frame.pool = game.drawCandidates;
        frame.resources = game.decks.resource.size();
        frame.gold = game.decks.gold.size();
        frame.goals.assign(game.commonObjectives.begin(), game.commonObjectives.end());
        frame.board = player.turn.board;
        frame.symbols = countVisibleSymbols(frame.board);
        if (stage == Stage::Draw && player.control == PlayerControl::Human) {
            frame.hand = player.turn.hand;
            frame.secret = player.secretObjective;
        }
        send(stage);
    }

    void choose(Stage stage, const Hand& hand, std::optional<std::size_t> draw,
                std::optional<std::size_t> selected = {}, CardSide side = CardSide::Front,
                const std::vector<BoardPosition>& legal = {},
                std::optional<std::size_t> preview = {}) {
        frame.hand = hand;
        if (draw) frame.pool.at(*draw).reset();
        frame.selected = selected;
        frame.side = side;
        frame.legal = legal;
        frame.preview = preview;
        send(stage);
    }
};

inline thread_local Observer* observer = nullptr;
} // namespace codex::monitor
