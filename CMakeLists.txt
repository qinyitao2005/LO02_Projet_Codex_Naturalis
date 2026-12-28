cmake_minimum_required(VERSION 3.16)
project(group_project_new LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(group_project_new STATIC
    cards/card.cpp
    cards/card.h
    cards/card_generator.h
    cards/starting_card_generator.cpp
    cards/resource_card_generator.cpp
    cards/gold_card_generator.cpp
    cards/objective_card_generator.cpp
    game/agent_factory.cpp
    scoring/final_score.cpp
    scoring/objective_score.cpp
    controller/game_controller.cpp
    initialization/game_start.cpp
    initialization/game_initialization.cpp
    Tybor_Kwelein/tybor_turn.cpp
    display/card_panel.cpp
    display/display_objective_cards.cpp
    display/display_playable_card.cpp
    display/display_starting_card.cpp
    turn/board_symbols.cpp
    turn/card_actions.cpp
    turn/player_turn.cpp
    turn/display_board_preview.cpp
    turn/display_draw_candidates.cpp
    turn/display_hand.cpp
    turn/scan_legal_positions.cpp
    turn/check_placement.cpp
    turn/record_placement_score.cpp
    turn/turn_executor.cpp
    turn/turn_state.cpp
)
target_include_directories(group_project_new PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

add_executable(codex_game main.cpp)
target_link_libraries(codex_game PRIVATE group_project_new)

if(WIN32)
    # Console subsystem by design. Build explicitly to keep default CI unchanged.
    add_executable(codex_gui EXCLUDE_FROM_ALL main.cpp gui/window.cpp gui/renderer.cpp)
    target_compile_definitions(codex_gui PRIVATE CODEX_GUI NOMINMAX UNICODE _UNICODE)
    target_link_libraries(codex_gui PRIVATE group_project_new gdiplus gdi32 user32)
    if(MSVC)
        target_compile_options(codex_gui PRIVATE /utf-8)
    elseif(MINGW)
        target_link_options(codex_gui PRIVATE -static)
    endif()
endif()

if(MSVC)
    target_compile_options(group_project_new PRIVATE /utf-8)
    target_compile_options(codex_game PRIVATE /utf-8)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(codex_tests
        tests/test_main.cpp
        tests/card_tests.cpp
        tests/objective_tests.cpp
        tests/game_tests.cpp
    )
    target_link_libraries(codex_tests PRIVATE group_project_new)
    if(MSVC)
        target_compile_options(codex_tests PRIVATE /utf-8)
    endif()
    add_test(NAME codex_tests COMMAND codex_tests)
endif()

if(WIN32)
    add_executable(codex_recording EXCLUDE_FROM_ALL
        main.cpp gui/window.cpp gui/renderer.cpp recording/controller.cpp)
    target_compile_definitions(codex_recording PRIVATE CODEX_GUI CODEX_RECORDING NOMINMAX UNICODE _UNICODE)
    target_link_libraries(codex_recording PRIVATE group_project_new gdiplus gdi32 user32)
    if(MSVC)
        target_compile_options(codex_recording PRIVATE /utf-8)
    elseif(MINGW)
        target_link_options(codex_recording PRIVATE -static)
    endif()
endif()
