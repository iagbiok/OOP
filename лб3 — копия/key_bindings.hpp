#ifndef KEY_BINDINGS_HPP
#define KEY_BINDINGS_HPP

#include <map>
#include <string>

#include "command.hpp"

class KeyBindings{
private:
    std::map<char, Command> commandByKey;

    Command findCommandByName(const std::string& name) const;
    char findKey(Command command) const;

public:
    KeyBindings();

    void loadFromFile(const std::string& filePath);
    Command getCommand(char key) const;
    std::string describe() const;
};

#endif