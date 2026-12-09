#ifndef GAME_HPP
#define GAME_HPP

#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "battle.hpp"
#include "choice_menu.hpp"
#include "command.hpp"
#include "console_input.hpp"
#include "console_renderer.hpp"
#include "game_rules.hpp"
#include "game_rules_factory.hpp"
#include "modifier.hpp"
#include "player_controller.hpp"
#include "render_style.hpp"
#include "robot.hpp"
#include "robot_creator.hpp"
#include "save_system.hpp"
#include "standard_visualization.hpp"

template<typename LevelGenerator, typename Visualization = StandardVisualization>
class Game{
private:
    enum class MainMenuOption{
        NEW_GAME,
        LOAD_GAME,
        BACK
    };

    static const int FIRST_LEVEL_INDEX = 0;

    LevelGenerator levelGenerator;
    Visualization visualization;
    ConsoleRenderer& renderer;
    ConsoleInput& input;
    ChoiceMenu choiceMenu;
    PlayerController playerController;
    SaveSystem saveSystem;
    RobotCreator robotCreator;
    GameRulesFactory rulesFactory;
    std::unique_ptr<Battle> battle;
    int levelIndex;

    void applyVisualization();
    void render() const;
    void startNewGame();
    bool loadGame(std::string& failureReason);
    void saveGame();
    void play();
    bool handleCommand(Command command);
    bool finishLevel();
    void startNextLevel();

public:
    Game(ConsoleRenderer& renderer, ConsoleInput& input, LevelGenerator levelGenerator,
        Visualization visualization, const std::string& saveFilePath);

    void run();
};

template<typename LevelGenerator, typename Visualization>
Game<LevelGenerator, Visualization>::Game(ConsoleRenderer& renderer, ConsoleInput& input,
    LevelGenerator levelGenerator, Visualization visualization, const std::string& saveFilePath) :
        levelGenerator{std::move(levelGenerator)}, visualization{std::move(visualization)},
        renderer{renderer}, input{input}, choiceMenu{renderer, input},
        playerController{renderer, input}, saveSystem{saveFilePath}, robotCreator{},
        rulesFactory{}, battle{}, levelIndex{FIRST_LEVEL_INDEX} {}

template<typename LevelGenerator, typename Visualization>
void Game<LevelGenerator, Visualization>::applyVisualization(){
    try{
        this->renderer.setStyle(this->visualization.createStyle());
    }catch(const std::exception& error){
        this->renderer.setStyle(RenderStyle());
        this->renderer.showNotice(std::string("Visualization file is not used (") + error.what()
            + "), standard visualization is set");
    }
}

template<typename LevelGenerator, typename Visualization>
void Game<LevelGenerator, Visualization>::render() const{
    this->renderer.render(this->battle->getField(), this->battle->getRobots(),
        this->battle->getFactories(), this->battle->getMessage(), this->levelIndex + 1,
        this->battle->getRules().describe());
}

template<typename LevelGenerator, typename Visualization>
void Game<LevelGenerator, Visualization>::startNewGame(){
    this->levelIndex = FIRST_LEVEL_INDEX;
    const int difficulty =
        this->choiceMenu.choose("Choose difficulty:", this->rulesFactory.getDifficultyNames());
    const GameRules rules = this->rulesFactory.create(difficulty);

    Robot player = this->robotCreator.createPlayer();
    this->playerController.chooseStartingAbility(player);
    this->battle = std::make_unique<Battle>(
        this->levelGenerator.generate(this->levelIndex, std::move(player), rules));
}

template<typename LevelGenerator, typename Visualization>
bool Game<LevelGenerator, Visualization>::loadGame(std::string& failureReason){
    try{
        int loadedLevelIndex = 0;
        Battle loadedBattle =
            this->saveSystem.load(this->levelGenerator.getName(), loadedLevelIndex);
        if(!this->levelGenerator.hasLevel(loadedLevelIndex)){
            throw std::invalid_argument("level number is out of range for this game mode");
        }
        this->battle = std::make_unique<Battle>(std::move(loadedBattle));
        this->levelIndex = loadedLevelIndex;
        return true;
    }catch(const std::exception& error){
        failureReason = error.what();
        return false;
    }
}

template<typename LevelGenerator, typename Visualization>
void Game<LevelGenerator, Visualization>::saveGame(){
    try{
        this->saveSystem.save(this->levelGenerator.getName(), this->levelIndex, *this->battle);
        this->battle->addMessage("Game saved");
    }catch(const std::exception& error){
        this->battle->addMessage(std::string("Cannot save game: ") + error.what());
    }
}

template<typename LevelGenerator, typename Visualization>
void Game<LevelGenerator, Visualization>::startNextLevel(){
    const GameRules rules = this->battle->getRules();
    Robot player = this->battle->releasePlayer();
    player.prepareForNextLevel(rules.hasModifier(Modifier::KEEP_STATUSES));
    this->battle = std::make_unique<Battle>(
        this->levelGenerator.generate(this->levelIndex, std::move(player), rules));
    this->battle->addMessage("\nLevel " + std::to_string(this->levelIndex + 1) + " started\n");
}

template<typename LevelGenerator, typename Visualization>
bool Game<LevelGenerator, Visualization>::finishLevel(){
    this->render();
    if(!this->battle->isPlayerAlive()){
        this->renderer.showResult(ConsoleRenderer::Result::LOSE, this->levelIndex);
        return false;
    }

    ++this->levelIndex;
    if(!this->levelGenerator.hasLevel(this->levelIndex)){
        this->renderer.showResult(ConsoleRenderer::Result::WIN, this->levelIndex);
        return false;
    }
    this->startNextLevel();
    return true;
}

template<typename LevelGenerator, typename Visualization>
bool Game<LevelGenerator, Visualization>::handleCommand(Command command){
    bool turnEnded = false;
    switch(command){
    case Command::MOVE_UP:
        turnEnded = this->battle->movePlayer(0, -1);
        break;
    case Command::MOVE_LEFT:
        turnEnded = this->battle->movePlayer(-1, 0);
        break;
    case Command::MOVE_DOWN:
        turnEnded = this->battle->movePlayer(0, 1);
        break;
    case Command::MOVE_RIGHT:
        turnEnded = this->battle->movePlayer(1, 0);
        break;
    case Command::USE_ABILITY:
        this->playerController.useAbility(*this->battle);
        break;
    case Command::SWITCH_VIEW_MODE:
        this->renderer.switchMode();
        break;
    case Command::SKIP_TURN:
        turnEnded = true;
        break;
    case Command::SAVE_GAME:
        this->saveGame();
        break;
    case Command::LOAD_GAME:{
        std::string failureReason;
        if(this->loadGame(failureReason)){
            this->battle->addMessage("Game loaded");
        }else{
            this->battle->addMessage("Cannot load game: " + failureReason);
        }
        break;
    }
    case Command::EXIT_TO_MENU:
        return false;
    default:
        this->battle->addMessage("Unknown command, try again");
        break;
    }

    if(turnEnded && !this->battle->isComplete()){
        this->battle->finishPlayerTurn();
    }
    return true;
}

template<typename LevelGenerator, typename Visualization>
void Game<LevelGenerator, Visualization>::play(){
    this->renderer.begin();

    bool gameRunning = true;
    while(gameRunning){
        this->playerController.resolveRankUps(*this->battle);
        if(this->battle->isComplete()){
            gameRunning = this->finishLevel();
            continue;
        }

        this->render();
        this->battle->clearMessage();

        const Robot& player = this->battle->getPlayer();
        if(player.getMovementPoints() <= 0){
            this->battle->addMessage("No movement points left, turn ends");
            this->battle->finishPlayerTurn();
            continue;
        }

        this->renderer.showTurnPhrase(player, this->input.describeControls());
        gameRunning = this->handleCommand(this->input.readCommand());
    }
}

template<typename LevelGenerator, typename Visualization>
void Game<LevelGenerator, Visualization>::run(){
    const std::vector<std::string> options = {"New game", "Load game", "Back"};

    this->applyVisualization();
    bool menuOpen = true;
    while(menuOpen){
        const MainMenuOption option =
            static_cast<MainMenuOption>(this->choiceMenu.choose("Main menu:", options));
        switch(option){
        case MainMenuOption::NEW_GAME:
            this->startNewGame();
            this->play();
            break;
        case MainMenuOption::LOAD_GAME:{
            std::string failureReason;
            if(this->loadGame(failureReason)){
                this->play();
            }else{
                this->renderer.showNotice("Cannot load game: " + failureReason);
            }
            break;
        }
        case MainMenuOption::BACK:
            menuOpen = false;
            break;
        }
    }
}

#endif