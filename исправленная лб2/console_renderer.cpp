#include <iostream>
#include <sstream>
 
#ifdef _WIN32
#include <windows.h>
#endif
 
#include "console_renderer.hpp"
#include "field.hpp"
#include "robot.hpp"
#include "robot_factory.hpp"
 
namespace{
    constexpr char PLAYER_SYMB = 'P';
    constexpr char FRIENDLY_SYMB = 'D';
    constexpr char ENEMY_SYMB = 'E';
    constexpr char PASSABLE_SYMB = '_';
    constexpr char IMPASSIBLE_SYMB = 'X';
    constexpr char FACTORY_SYMB = '@';
 
    const char* const CURSOR_HOME = "\x1b[H";
    const char* const CLEAR_SCREEN = "\x1b[2J";
    const char* const CLEAR_LINE_END = "\x1b[K";
    const char* const CLEAR_BELOW = "\x1b[J";

    const char* const RESET_COLOR = "\x1b[0m";
    const char* const ENEMY_COLOR = "\x1b[1;37;41m";
    const char* const IMPASSIBLE_COLOR = "\x1b[30;43m";
    const char* const STATUS_CELL_COLOR = "\x1b[1;37;45m";
 
    void enableAnsi(){
#ifdef _WIN32
        HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD mode = 0;
        if(handle != INVALID_HANDLE_VALUE && GetConsoleMode(handle, &mode)){
            SetConsoleMode(handle, mode | 0x0004);
        }
#endif
    }
}

ConsoleRenderer::ConsoleRenderer() : mode{Mode::STANDARD} {}

std::string ConsoleRenderer::getModeName() const{
    switch(this->mode){
    case Mode::ENEMIES:
        return "enemies highlighted";
    case Mode::IMPASSABLE_CELLS:
        return "impassable cells highlighted";
    case Mode::STATUS_CELLS:
        return "status cells highlighted";
    default:
        return "standard";
    }
}
 
void ConsoleRenderer::begin() const{
    enableAnsi();
    std::cout << CLEAR_SCREEN << CURSOR_HOME << std::flush;
}
void ConsoleRenderer::render(const Field& field, const std::vector<Robot>& robots,
    const std::vector<RobotFactory>& factories, const std::string& message) const{
    std::vector<Position> factoryCells;
    for(const auto& factory : factories){
        for(const auto& cell : factory.getOccupiedCells()){
            factoryCells.push_back(cell);
        }
    }
 
    std::ostringstream frame;
    frame << CURSOR_HOME;
 
    for(int y = 0; y < field.getHeight(); y++){
        for(int x = 0; x < field.getWidth(); x++){
            const Position position(x, y);

            char symbol;
            if(field.isPassable(position)){
                symbol = PASSABLE_SYMB;
            }else{
                symbol = IMPASSIBLE_SYMB;
            }
 
            bool isEnemy = false;
            const int robotId = field.getRobotIdAt(position);
            if(robotId != Field::NO_ROBOT){
                const Robot& robot = robots[robotId];
                if(robot.ifPlayer()){
                    symbol = PLAYER_SYMB;
                }else if(robot.ifFriendly()){
                    symbol = FRIENDLY_SYMB;
                }else{
                    symbol = ENEMY_SYMB;
                    isEnemy = true;
                }
            }
 
            for(const auto& factoryCell : factoryCells){
                if(factoryCell == position){
                    symbol = FACTORY_SYMB;
                    break;
                }
            }

            std::string color;
            if(this->mode == Mode::ENEMIES && isEnemy){
                color = ENEMY_COLOR;
            }else if(this->mode == Mode::IMPASSABLE_CELLS && !field.isPassable(position)){
                color = IMPASSIBLE_COLOR;
            }else if(this->mode == Mode::STATUS_CELLS && field.getCell(position).hasStatuses()){
                color = STATUS_CELL_COLOR;
            }
 
            if(color.empty()){
                frame << symbol << ' ';
            }else{
                frame << color << symbol << RESET_COLOR << ' ';
            }
        }
        frame << CLEAR_LINE_END << '\n';
    }
    frame << CLEAR_LINE_END << '\n';
 
    for(const auto& robot : robots){
        if(!robot.ifAlive() && !robot.ifPlayer() && !robot.ifFriendly()){
            continue;
        }
        std::string aliveRobbot;
        if(robot.ifAlive()){
            aliveRobbot = "";
        }else{
            aliveRobbot = " [DEAD]";
        }
        frame << robot.getName()
            << " HP=" << robot.getHealth() << '/' << robot.getMaxHealth()
            << " ATK=" << robot.getAttack()
            << " EN=" << robot.getEnergy() << '/' << robot.getMaxEnergy()
            << " EXP=" << robot.getCurrentExp() << '/' << robot.getExpToUp()
            << " Rank=" << robot.getRank()
            << aliveRobbot
            << CLEAR_LINE_END << '\n';
        for(const auto& statusName : robot.getStatusNames()){
            frame << " <" << statusName << '>';
        }
        frame << CLEAR_LINE_END << '\n';
        
        if(robot.ifPlayer()){
            frame << "  Abilities:";
            for(const auto& abilityName : robot.getAbilityNames()){
                frame << " [" << abilityName << ']';
            }
            frame << CLEAR_LINE_END << '\n';
        }
    }
 
    frame << CLEAR_LINE_END << '\n';
    frame << "[" << getModeName() << "]\n" << message << CLEAR_LINE_END << '\n';
    frame << CLEAR_BELOW;
 
    std::cout << frame.str() << std::flush;
}

void ConsoleRenderer::showTurnPhrase(const Robot& player) const{
    std::cout << "Your turn. MP=" << player.getMovementPoints() << "/" << player.getSpeed()
        << ". Press w/a/s/d to move, e to use ability, v to switch display mode, q to skip turn: " << std::flush;
}
void ConsoleRenderer::showMenu(const std::string& title, const std::vector<std::string>& options) const{
    std::cout << title << '\n';
    for(std::size_t index = 0; index < options.size(); index++){
        std::cout << index + 1 << ") " << options[index] << '\n';
    }
}
void ConsoleRenderer::showChoicePhrase(int optionCount) const{
    std::cout << "Your choice (1-" << optionCount << "): " << std::flush;
}
void ConsoleRenderer::showWrongChoice() const{
    std::cout << "No such option\n";
}
void ConsoleRenderer::showNotANumber() const{
    std::cout << "Enter a number\n";
}
void ConsoleRenderer::showTargetPhrase() const{
    std::cout << "Enter target offset dx dy from you (x grows to the right, y grows down): "
        << std::flush;
}
void ConsoleRenderer::showResult(Result result) const{
    switch(result){
    case Result::WIN:
        std::cout << "You win!\n";
        break;
    case Result::LOSE:
        std::cout << "You lose!\n";
        break;
    case Result::INPUT_CLOSED:
        std::cout << "Input closed, game aborted.\n";
        break;
    }
}

void ConsoleRenderer::switchMode(){
    this->mode = static_cast<Mode>((static_cast<int>(this->mode) + 1) % MODE_COUNT);
}