#include <iostream>
#include <sstream>

#include "console_renderer.hpp"
#include "field.hpp"
#include "robot.hpp"
#include "robot_factory.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

namespace{
    const char* const CURSOR_HOME = "\x1b[H";
    const char* const CLEAR_SCREEN = "\x1b[2J";
    const char* const CLEAR_LINE_END = "\x1b[K";
    const char* const CLEAR_BELOW = "\x1b[J";

    const char* const RESET_COLOR = "\x1b[0m";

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

ConsoleRenderer::ConsoleRenderer() : mode{RenderMode::STANDARD}, style{} {}

std::string ConsoleRenderer::getModeName() const{
    switch(this->mode){
    case RenderMode::ENEMIES:
        return "enemies highlighted";
    case RenderMode::IMPASSABLE_CELLS:
        return "impassable cells highlighted";
    case RenderMode::STATUS_CELLS:
        return "status cells highlighted";
    default:
        return "standard";
    }
}

RenderEntity ConsoleRenderer::chooseEntity(const Field& field, const std::vector<Robot>& robots,
        const Position& position, bool isFactoryCell) const{
    if(isFactoryCell){
        return RenderEntity::FACTORY;
    }
    const int robotId = field.getRobotIdAt(position);
    if(robotId != Field::NO_ROBOT){
        if(robots[robotId].ifPlayer()){
            return RenderEntity::PLAYER;
        }
        if(robots[robotId].ifFriendly()){
            return RenderEntity::FRIENDLY;
        }
        return RenderEntity::ENEMY;
    }

    if(!field.isPassable(position)){
        return RenderEntity::IMPASSABLE_CELL;
    }
    if(field.getCell(position).hasStatuses()){
        return RenderEntity::STATUS_CELL;
    }
    return RenderEntity::PASSABLE_CELL;
}

void ConsoleRenderer::begin() const{
    enableAnsi();
    std::cout << CLEAR_SCREEN << CURSOR_HOME << std::flush;
}
void ConsoleRenderer::render(const Field& field, const std::vector<Robot>& robots,
        const std::vector<RobotFactory>& factories, const std::string& message, int levelNumber,
        const std::string& rulesDescription) const{
    std::vector<Position> factoryCells;
    for(auto& factory : factories){
        for(auto& cell : factory.getOccupiedCells()){
            factoryCells.push_back(cell);
        }
    }

    std::ostringstream frame;
    frame << CURSOR_HOME;
    frame << "Level " << levelNumber << " | " << rulesDescription << CLEAR_LINE_END << '\n';
 
    for(int y = 0; y < field.getHeight(); y++){
        for(int x = 0; x < field.getWidth(); x++){
            const Position position(x, y);

            bool isFactoryCell = false;
            for(auto& factoryCell : factoryCells){
                if(factoryCell == position){
                    isFactoryCell = true;
                    break;
                }
            }

            const RenderEntity entity = this->chooseEntity(field, robots, position, isFactoryCell);
            const char symbol = this->style.getSymbol(this->mode, entity);
            const std::string& color = this->style.getColorCode(this->mode, entity);

            if(color.empty()){
                frame << symbol << ' ';
            }else{
                frame << color << symbol << RESET_COLOR << ' ';
            }
        }
        frame << CLEAR_LINE_END << '\n';
    }
    frame << CLEAR_LINE_END << '\n';

    for(auto& robot : robots){
        if(!robot.ifAlive() && !robot.ifPlayer() && !robot.ifFriendly()){
            continue;
        }
        std::string aliveRobot;
        if(robot.ifAlive()){
            aliveRobot = "";
        }else{
            aliveRobot = " [DEAD]";
        }
        frame << robot.getName()
            << " HP=" << robot.getHealth() << '/' << robot.getMaxHealth()
            << " ATK=" << robot.getAttack()
            << " EN=" << robot.getEnergy() << '/' << robot.getMaxEnergy()
            << " EXP=" << robot.getCurrentExp() << '/' << robot.getExpToUp()
            << " Rank=" << robot.getRank() << aliveRobot
            << CLEAR_LINE_END << '\n';
        for(auto& statusName : robot.getStatusNames()){
            frame << " <" << statusName << '>';
        }
        frame << CLEAR_LINE_END << '\n';
        
        if(robot.ifPlayer()){
            frame << "  Abilities:";
            for(auto& abilityName : robot.getAbilityNames()){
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

void ConsoleRenderer::showTurnPhrase(const Robot& player,
        const std::string& controlsDescription) const{
    std::cout << "Your turn. MP=" << player.getMovementPoints() << "/" << player.getSpeed()
        << ".\nControls: " << controlsDescription << "\nCommand: " << std::flush;
}
void ConsoleRenderer::showNotice(const std::string& text) const{
    std::cout << text << '\n';
}
void ConsoleRenderer::showMenu(const std::string& title,
        const std::vector<std::string>& options) const{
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
void ConsoleRenderer::showResult(Result result, int completedLevels) const{
    switch(result){
    case Result::WIN:
        std::cout << "You win!";
        break;
    case Result::LOSE:
        std::cout << "You lose!";
        break;
    }
    std::cout << " Levels completed: " << completedLevels << '\n';
}

void ConsoleRenderer::switchMode(){
    this->mode = static_cast<RenderMode>((static_cast<int>(this->mode) + 1) % MODE_COUNT);
}
void ConsoleRenderer::setStyle(const RenderStyle& style){
    this->style = style;
}