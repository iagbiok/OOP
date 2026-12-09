#include <cstdlib>
#include <ctime>
#include <exception>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "game_launcher.hpp"
#include "choice_menu.hpp"
#include "fixed_level_generator.hpp"
#include "game.hpp"
#include "file_visualization.hpp"
#include "infinite_level_generator.hpp"
#include "input_closed_error.hpp"
#include "random_level_generator.hpp"
#include "standard_visualization.hpp"

namespace{
    const std::string CONTROLS_FILE_PATH = "controls.txt";
    const std::string LEVELS_FILE_PATH = "levels.txt";
    const std::string SAVE_FILE_PATH = "savegame.txt";
    const std::string VISUALIZATION_FILE_PATH = "visual.txt";

    const int RANDOM_LEVEL_COUNT = 5;

    enum class GameMode{
        FIXED_LEVELS,
        RANDOM_LEVELS,
        INFINITE,
        BACK
    };

    enum class VisualizationOption{
        STANDARD,
        FROM_FILE,
        EXIT
    };
}

KeyBindings GameLauncher::loadKeyBindings() const{
    KeyBindings keyBindings;
    try{
        keyBindings.loadFromFile(CONTROLS_FILE_PATH);
    }catch(const std::exception& error){
        this->renderer.showNotice(std::string("Controls file is not used (") + error.what()
            + "), default controls are set");
    }
    return keyBindings;
}

template<typename LevelGenerator, typename Visualization>
void GameLauncher::playGame(ConsoleInput& input, LevelGenerator levelGenerator,
        Visualization visualization){
    Game<LevelGenerator, Visualization> game(this->renderer, input, std::move(levelGenerator),
        std::move(visualization), SAVE_FILE_PATH);
    game.run();
}

template<typename Visualization>
void GameLauncher::playFixedLevels(ConsoleInput& input, Visualization visualization){
    std::unique_ptr<FixedLevelGenerator> levelGenerator;
    try{
        levelGenerator = std::make_unique<FixedLevelGenerator>(LEVELS_FILE_PATH);
    }catch(const std::exception& error){
        this->renderer.showNotice(std::string("Cannot load levels: ") + error.what());
        return;
    }
    this->playGame(input, *levelGenerator, std::move(visualization));
}

template<typename Visualization>
void GameLauncher::chooseGameMode(ConsoleInput& input, Visualization visualization){
    const ChoiceMenu choiceMenu(this->renderer, input);
    const std::vector<std::string> options = {"Fixed levels",
        "Random levels (" + std::to_string(RANDOM_LEVEL_COUNT) + ")", "Infinite mode", "Back"};

    bool modeMenuOpen = true;
    while(modeMenuOpen){
        const GameMode mode =
            static_cast<GameMode>(choiceMenu.choose("Select game mode:", options));
        switch(mode){
        case GameMode::FIXED_LEVELS:
            this->playFixedLevels(input, visualization);
            break;
        case GameMode::RANDOM_LEVELS:
            this->playGame(input, RandomLevelGenerator<RANDOM_LEVEL_COUNT>(), visualization);
            break;
        case GameMode::INFINITE:
            this->playGame(input, InfiniteLevelGenerator(), visualization);
            break;
        case GameMode::BACK:
            modeMenuOpen = false;
            break;
        }
    }
}

void GameLauncher::run(){
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    this->renderer.begin();

    ConsoleInput input(this->loadKeyBindings());
    const ChoiceMenu choiceMenu(this->renderer, input);
    const std::vector<std::string> options = {"Standard", "Configured in " +
        VISUALIZATION_FILE_PATH, "Exit"};

    try{
        bool launcherRunning = true;
        while(launcherRunning){
            const VisualizationOption option =
                static_cast<VisualizationOption>(choiceMenu.choose("Select visualization:",
                    options));
            switch(option){
            case VisualizationOption::STANDARD:
                this->chooseGameMode(input, StandardVisualization());
                break;
            case VisualizationOption::FROM_FILE:
                this->chooseGameMode(input, FileVisualization(VISUALIZATION_FILE_PATH));
                break;
            case VisualizationOption::EXIT:
                launcherRunning = false;
                break;
            }
        }
    }catch(const InputClosedError&){
        this->renderer.showNotice("Input closed, game aborted.");
    }
}