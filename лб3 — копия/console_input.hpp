#ifndef CONSOLE_INPUT_HPP
#define CONSOLE_INPUT_HPP

#include <string>

#include "command.hpp"
#include "key_bindings.hpp"
#include "position.hpp"

class ConsoleInput{
private:
    KeyBindings keyBindings;

    void handleFailedRead() const;

public:
    explicit ConsoleInput(const KeyBindings& keyBindings);

    Command readCommand() const;
    bool readNumber(int& number) const;
    bool readTargetOffset(Position& offset) const;
    std::string describeControls() const;
};

#endif