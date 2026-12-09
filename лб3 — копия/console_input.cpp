#include <iostream>

#include "console_input.hpp"
#include "input_closed_error.hpp"

ConsoleInput::ConsoleInput(const KeyBindings& keyBindings) : keyBindings{keyBindings} {}

void ConsoleInput::handleFailedRead() const{
    if(std::cin.eof()){
        throw InputClosedError();
    }
    std::cin.clear();
    std::cin.ignore(10000, '\n');
}

Command ConsoleInput::readCommand() const{
    char key = 0;
    if(!(std::cin >> key)){
        this->handleFailedRead();
        return Command::UNKNOWN;
    }
    return this->keyBindings.getCommand(key);
}
bool ConsoleInput::readNumber(int& number) const{
    if(std::cin >> number){
        return true;
    }
    this->handleFailedRead();
    return false;
}
bool ConsoleInput::readTargetOffset(Position& offset) const{
    int offsetX = 0;
    int offsetY = 0;
    if(std::cin >> offsetX >> offsetY){
        offset = Position(offsetX, offsetY);
        return true;
    }
    this->handleFailedRead();
    return false;
}
std::string ConsoleInput::describeControls() const{
    return this->keyBindings.describe();
}