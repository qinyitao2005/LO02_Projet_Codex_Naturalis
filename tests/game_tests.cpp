#include "test_framework.h"
#include "test_helpers.h"

#include "controller/game_controller.h"
#include "game/game_state.h"
#include "initialization/game_initialization.h"
#include "initialization/game_start.h"
#include "scoring/final_score.h"
#include "turn/player_turn.h"
#include "turn/turn_executor.h"

#include <array>
#include <cstddef>
#include <memory>
#include <random>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace codex;
using namespace test_helpers;

namespace {

PlayerTurnState scoringTurn() {
    PlayerTurnState turn;
    turn.board.push_back(placed(BoardCard{startingCard()}, {0, 0}));
    for (int i = 0; i < 3; ++i) {
        turn.hand.push_back(PlayableCard{resourceCard(1)});
    }
    return turn;
}

std::vector<std::unique_ptr<PlayerAgent>> frontAgents(
    const FrontScoringAgent*& first, const FrontScoringAgent*& second) {
    std::vector<std::unique_ptr<PlayerAgent>> agents;
    auto firstAgent = std::make_unique<FrontScoringAgent>();
    auto secondAgent = std::make_unique<FrontScoringAgent>();
    first = firstAgent.get();
    second = secondAgent.get();
    agents.push_back(std::move(firstAgent));
    agents.push_back(std::move(secondAgent));
    return agents;
}

} // namespace

TEST_CASE(Read_game_setup_uses_default_twenty_and_retries_invalid_input) {
    CHECK_EQ(defaultFinalRoundScore, 20);

    {
        std::istringstream input{"\n2\nAlice\nBob\n\n"};
        std::ostringstream output;
        const auto setup = readGameSetup(input, output);
        CHECK(setup.has_value());
        if (setup) {
            CHECK(setup->mode == GameMode::Multiplayer);
            CHECK_EQ(setup->playerNames.size(), std::size_t{2});
            CHECK_EQ(setup->playerNames[0], std::string("Alice"));
            CHECK_EQ(setup->playerNames[1], std::string("Bob"));
            CHECK_EQ(setup->finalRoundScore, 20);
        }
    }
    {
        std::istringstream input{"\nx\n0\n2\n  Alice  \nBob\n7\n"};
        std::ostringstream output;
        const auto setup = readGameSetup(input, output);
        CHECK(setup.has_value());
        if (setup) {
            CHECK_EQ(setup->playerNames.size(), std::size_t{2});
            CHECK_EQ(setup->playerNames[0], std::string("Alice"));
            CHECK_EQ(setup->finalRoundScore, 7);
        }
    }
    {
        std::istringstream input{"\n1\nSoloist\n\n"};
        std::ostringstream output;
        const auto setup = readGameSetup(input, output);
        CHECK(setup.has_value());
        if (setup) {
            CHECK(setup->mode == GameMode::Solo);
            CHECK_EQ(setup->finalRoundScore, 20);
        }
    }
    {
        std::istringstream input{""};
        std::ostringstream output;
        CHECK(!readGameSetup(input, output).has_value());
    }
}

TEST_CASE(Initialize_solo_gives_tybor_no_objective) {
    GameSetup setup{GameMode::Solo, {"Hero"}, defaultFinalRoundScore};
    std::mt19937 rng(424242);
    CardDecks decks{generateStartingCards(rng), generateResourceCards(rng),
                    generateGoldCards(rng), generateObjectiveCards()};
    std::istringstream input{"\n1\n1\n\n"};
    std::ostringstream output;
    const auto game = initializeGame(setup, std::move(decks), rng, input, output);
    CHECK(game.has_value());
    if (game) {
        CHECK_EQ(game->players.size(), std::size_t{2});
        CHECK(game->players[0].control == PlayerControl::Human);
        CHECK(game->players[0].secretObjective.has_value());
        CHECK(game->players[1].control == PlayerControl::Computer);
        CHECK(!game->players[1].secretObjective.has_value());
        CHECK_EQ(game->players[0].turn.hand.size(), std::size_t{3});
        CHECK_EQ(game->players[1].turn.hand.size(), std::size_t{3});
        CHECK_EQ(game->players[0].turn.board.size(), std::size_t{1});
        CHECK_EQ(game->players[1].turn.board.size(), std::size_t{1});
        for (const auto& slot : game->drawCandidates) {
            CHECK(slot.has_value());
        }
        CHECK_EQ(game->finalRoundScore, 20);
    }
}

TEST_CASE(Human_agent_scripted_input_draws_and_places_through_executor) {
    {
        PlayerTurnState turn;
        turn.board.push_back(placed(BoardCard{startingCard()}, {0, 0}));
        for (int i = 0; i < 3; ++i) {
            turn.hand.push_back(PlayableCard{resourceCard(1)});
        }
        GameState game = makeGame(GameMode::Solo, {humanPlayer("Alice", turn)});
        std::istringstream input{"9 1 1 1 y\n"};
        std::ostringstream output;
        HumanAgent agent(input, output);
        const auto result = executeTurn(game, 0, agent, output);
        CHECK(result == TurnResult::Played);
        CHECK_EQ(game.players[0].turn.hand.size(), std::size_t{2});
        CHECK_EQ(game.players[0].turn.board.size(), std::size_t{2});
        CHECK_EQ(game.players[0].turn.score, 1);
        CHECK(output.str().find("Choose a number from") != std::string::npos);
    }
    {
        PlayerTurnState turn;
        turn.board.push_back(placed(BoardCard{startingCard()}, {0, 0}));
        turn.hand.push_back(PlayableCard{resourceCard(0)});
        turn.hand.push_back(PlayableCard{resourceCard(0)});
        GameState game = makeGame(GameMode::Solo, {humanPlayer("Alice", turn)});
        game.drawCandidates[0] = PlayableCard{resourceCard(7)};
        std::istringstream input{"y 1 3 1 1 y\n"};
        std::ostringstream output;
        HumanAgent agent(input, output);
        const auto result = executeTurn(game, 0, agent, output);
        CHECK(result == TurnResult::Played);
        CHECK(!game.drawCandidates[0].has_value());
        CHECK_EQ(game.players[0].turn.hand.size(), std::size_t{2});
        CHECK_EQ(game.players[0].turn.score, 7);
        CHECK_EQ(game.players[0].turn.board.size(), std::size_t{2});
    }
}

TEST_CASE(Turn_executor_rejects_invalid_actions_without_mutation) {
    PlayerTurnState turn;
    turn.board.push_back(placed(BoardCard{startingCard()}, {0, 0}));
    turn.hand.push_back(PlayableCard{resourceCard(1)});
    GameState game = makeGame(GameMode::Solo, {humanPlayer("Alice", turn)});
    game.drawCandidates[0] = PlayableCard{resourceCard(0)};

    std::ostringstream output;
    FixedAgent badPosition(
        AgentDecision::play(TurnAction{std::size_t{0}, std::size_t{1}, CardSide::Front, {9, 9}}));
    CHECK(executeTurn(game, 0, badPosition, output) == TurnResult::InvalidAction);
    CHECK(game.drawCandidates[0].has_value());
    CHECK_EQ(game.players[0].turn.hand.size(), std::size_t{1});
    CHECK_EQ(game.players[0].turn.board.size(), std::size_t{1});
    CHECK_EQ(game.players[0].turn.score, 0);

    FixedAgent badIndex(AgentDecision::play(
        TurnAction{std::nullopt, std::size_t{5}, CardSide::Front, {-1, -1}}));
    CHECK(executeTurn(game, 0, badIndex, output) == TurnResult::InvalidAction);
    CHECK_EQ(game.players[0].turn.hand.size(), std::size_t{1});

    PlayerTurnState goldTurn = turn;
    goldTurn.hand.clear();
    goldTurn.hand.push_back(PlayableCard{goldRecord(0, {2, 0, 0, 0}, emptyCorners, GoldScoringMode::Fixed)});
    GameState goldGame = makeGame(GameMode::Solo, {humanPlayer("Bob", goldTurn)});
    std::ostringstream goldOutput;
    FixedAgent frontWithoutResources(AgentDecision::play(
        TurnAction{std::nullopt, std::size_t{0}, CardSide::Front, {-1, -1}}));
    CHECK(executeTurn(goldGame, 0, frontWithoutResources, goldOutput) == TurnResult::InvalidAction);
    CHECK_EQ(goldGame.players[0].turn.score, 0);
    CHECK_EQ(goldGame.players[0].turn.hand.size(), std::size_t{1});

    FixedAgent backAllowed(AgentDecision::play(
        TurnAction{std::nullopt, std::size_t{0}, CardSide::Back, {-1, -1}}));
    CHECK(executeTurn(goldGame, 0, backAllowed, goldOutput) == TurnResult::Played);
    CHECK_EQ(goldGame.players[0].turn.hand.size(), std::size_t{0});
}

TEST_CASE(Computer_placement_uses_tybor_scoring_only_in_solo) {
    for (const auto mode : {GameMode::Solo, GameMode::Multiplayer}) {
        auto game = makeGame(mode, {computerPlayer("AI", scoringTurn())});
        FrontScoringAgent agent;
        std::ostringstream output;
        CHECK(executeTurn(game, 0, agent, output) == TurnResult::Played);
        CHECK_EQ(game.players[0].turn.score, mode == GameMode::Solo ? 0 : 1);
    }
}

TEST_CASE(Endgame_threshold_finishes_round_then_plays_one_final_turn) {
    GameState game = makeGame(
        GameMode::Multiplayer,
        {humanPlayer("Alice", scoringTurn()), humanPlayer("Bob", scoringTurn())}, 1);
    game.decks.resource.assign(8, resourceCard(0));
    game.decks.gold.assign(8, goldRecord(0, {0, 0, 0, 0}, emptyCorners, GoldScoringMode::Fixed));

    std::istringstream input{std::string(64, '\n')};
    std::ostringstream output;
    const FrontScoringAgent* first = nullptr;
    const FrontScoringAgent* second = nullptr;
    auto agents = frontAgents(first, second);
    const auto reason = playGame(game, agents, input, output);

    CHECK(reason == GameEndReason::ReadyForFinalScore);
    CHECK_EQ(first->calls, std::size_t{2});
    CHECK_EQ(second->calls, std::size_t{2});
    CHECK_EQ(game.players[0].turn.score, 2);
    CHECK_EQ(game.players[1].turn.score, 2);
    CHECK_EQ(game.players[0].turn.hand.size(), std::size_t{1});
    CHECK(output.str().find("final turn") != std::string::npos);
    CHECK(output.str().find("Round 2") != std::string::npos);
    CHECK(output.str().find("Round 3") == std::string::npos);
}

TEST_CASE(Endgame_empty_draw_piles_trigger_a_final_turn_round) {
    GameState game = makeGame(
        GameMode::Multiplayer,
        {humanPlayer("Alice", scoringTurn()), humanPlayer("Bob", scoringTurn())}, 999);

    std::istringstream input{std::string(64, '\n')};
    std::ostringstream output;
    const FrontScoringAgent* first = nullptr;
    const FrontScoringAgent* second = nullptr;
    auto agents = frontAgents(first, second);
    const auto reason = playGame(game, agents, input, output);

    CHECK(reason == GameEndReason::ReadyForFinalScore);
    CHECK_EQ(first->calls, std::size_t{2});
    CHECK_EQ(second->calls, std::size_t{2});
    CHECK_EQ(game.players[0].turn.score, 2);
    CHECK_EQ(game.players[1].turn.score, 2);
    CHECK(output.str().find("draw piles are empty") != std::string::npos);
    CHECK(output.str().find("final turn") != std::string::npos);
    CHECK(output.str().find("Round 3") == std::string::npos);
}

TEST_CASE(Endgame_round_with_no_playable_card_ends_the_game) {
    const std::array<CornerContent, 4> deadCorners{
        CornerContent::Dead, CornerContent::Dead, CornerContent::Dead, CornerContent::Dead};
    const auto deadTurn = [&] {
        PlayerTurnState turn;
        turn.board.push_back(placed(BoardCard{startingCard(deadCorners)}, {0, 0}));
        for (int i = 0; i < 3; ++i) {
            turn.hand.push_back(PlayableCard{resourceCard(1)});
        }
        return turn;
    };
    GameState game = makeGame(
        GameMode::Multiplayer,
        {humanPlayer("Alice", deadTurn()), humanPlayer("Bob", deadTurn())}, 20);

    std::istringstream input{std::string(16, '\n')};
    std::ostringstream output;
    const FrontScoringAgent* first = nullptr;
    const FrontScoringAgent* second = nullptr;
    auto agents = frontAgents(first, second);
    const auto reason = playGame(game, agents, input, output);

    CHECK(reason == GameEndReason::ReadyForFinalScore);
    CHECK_EQ(first->calls, std::size_t{0});
    CHECK_EQ(second->calls, std::size_t{0});
    CHECK(output.str().find("No player can place") != std::string::npos);
}

TEST_CASE(Final_score_tie_breaks_on_objectives_and_supports_joint_winners) {
    const std::array<CornerContent, 4> threePlants{
        CornerContent::Plant, CornerContent::Plant, CornerContent::Plant, CornerContent::Empty};
    PlayerTurnState first;
    first.score = 8;
    first.board.push_back(placed(BoardCard{startingCard(threePlants)}, {0, 0}));
    PlayerTurnState second;
    second.score = 10;

    GameState game = makeGame(
        GameMode::Multiplayer,
        {humanPlayer("Alice", first, threeSame(Kingdom::Plant, 2)),
         humanPlayer("Bob", second, threeSame(Kingdom::Plant, 2))});
    const auto result = calculateFinalScore(game);
    CHECK(result.has_value());
    if (result) {
        CHECK_EQ(result->size(), std::size_t{2});
        CHECK_EQ((*result)[0].total, 10);
        CHECK_EQ((*result)[0].objectivePoints, 2);
        CHECK_EQ((*result)[1].total, 10);
        CHECK_EQ((*result)[1].objectivePoints, 0);
        CHECK((*result)[0].isWinner);
        CHECK(!(*result)[1].isWinner);
    }

    GameState jointGame = makeGame(
        GameMode::Multiplayer,
        {humanPlayer("Alice", first, threeSame(Kingdom::Plant, 2)),
         humanPlayer("Bob", first, threeSame(Kingdom::Plant, 2))});
    const auto joint = calculateFinalScore(jointGame);
    CHECK(joint.has_value());
    if (joint) {
        CHECK_EQ(joint->size(), std::size_t{2});
        CHECK_EQ((*joint)[0].total, 10);
        CHECK((*joint)[0].isWinner);
        CHECK((*joint)[1].isWinner);
    }
}

TEST_CASE(Final_score_solo_requires_strictly_higher_total_and_ignores_tybor_objectives) {
    const std::array<CornerContent, 4> threePlants{
        CornerContent::Plant, CornerContent::Plant, CornerContent::Plant, CornerContent::Empty};
    PlayerTurnState human;
    human.score = 8;
    human.board.push_back(placed(BoardCard{startingCard(threePlants)}, {0, 0}));
    PlayerTurnState tybor;
    tybor.score = 10;
    tybor.board.push_back(placed(BoardCard{startingCard(threePlants)}, {0, 0}));
    const ObjectiveCard tyborObjective = threeSame(Kingdom::Plant, 2);

    GameState tied = makeGame(
        GameMode::Solo,
        {humanPlayer("Human", human, threeSame(Kingdom::Plant, 2)),
         computerPlayer("Tybor", tybor, tyborObjective)});
    const auto tiedResult = calculateFinalScore(tied);
    CHECK(tiedResult.has_value());
    if (tiedResult) {
        CHECK_EQ((*tiedResult)[0].total, 10);
        CHECK_EQ((*tiedResult)[0].objectivePoints, 2);
        CHECK_EQ((*tiedResult)[1].total, 10);
        CHECK_EQ((*tiedResult)[1].objectivePoints, 0);
        CHECK(!(*tiedResult)[0].isWinner);
        CHECK((*tiedResult)[1].isWinner);
    }

    PlayerTurnState humanAhead = human;
    humanAhead.score = 9;
    GameState ahead = makeGame(
        GameMode::Solo,
        {humanPlayer("Human", humanAhead, threeSame(Kingdom::Plant, 2)),
         computerPlayer("Tybor", tybor, tyborObjective)});
    const auto aheadResult = calculateFinalScore(ahead);
    CHECK(aheadResult.has_value());
    if (aheadResult) {
        CHECK((*aheadResult)[0].isWinner);
        CHECK(!(*aheadResult)[1].isWinner);
        CHECK_EQ((*aheadResult)[1].objectivePoints, 0);
    }

    // Common objectives must not score for Tybor either.
    PlayerTurnState emptyHuman;
    emptyHuman.score = 20;
    PlayerTurnState tyborWithPlants;
    tyborWithPlants.score = 10;
    tyborWithPlants.board = tybor.board;
    GameState withCommon = makeGame(
        GameMode::Solo,
        {humanPlayer("Human", emptyHuman), computerPlayer("Tybor", tyborWithPlants)});
    withCommon.commonObjectives =
        std::array<ObjectiveCard, commonObjectiveCount>{threeSame(Kingdom::Plant, 2),
                                                       threeSame(Kingdom::Plant, 2)};
    const auto commonResult = calculateFinalScore(withCommon);
    CHECK(commonResult.has_value());
    if (commonResult) {
        CHECK_EQ((*commonResult)[0].objectivePoints, 0);
        CHECK_EQ((*commonResult)[1].objectivePoints, 0);
        CHECK((*commonResult)[0].isWinner);
    }
}
