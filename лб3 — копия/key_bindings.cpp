#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

#include "key_bindings.hpp"

namespace{
    struct CommandInfo{
        const char* name;
        Command command;
        char defaultKey;
        const char* description;
    };

    const std::vector<CommandInfo> COMMAND_INFOS = {
        {"move_up", Command::MOVE_UP, 'w', "move up"},
        {"move_down", Command::MOVE_DOWN, 's', "move down"},
        {"move_left", Command::MOVE_LEFT, 'a', "move left"},
        {"move_right", Command::MOVE_RIGHT, 'd', "move right"},
        {"use_ability", Command::USE_ABILITY, 'e', "use ability"},
        {"switch_view", Command::SWITCH_VIEW_MODE, 'v', "switch display mode"},
        {"skip_turn", Command::SKIP_TURN, 'q', "skip turn"},
        {"save_game", Command::SAVE_GAME, 'k', "save game"},
        {"load_game", Command::LOAD_GAME, 'l', "load game"},
        {"exit_to_menu", Command::EXIT_TO_MENU, 'm', "exit to menu"}
    };
}

KeyBindings::KeyBindings() : commandByKey{} {
    for(auto& info : COMMAND_INFOS){
        this->commandByKey[info.defaultKey] = info.command;
    }
}

Command KeyBindings::findCommandByName(const std::string& name) const{
    for(auto& info : COMMAND_INFOS){
        if(name == info.name){
            return info.command;
        }
    }
    throw std::runtime_error("unknown command " + name);
}
char KeyBindings::findKey(Command command) const{
    for(auto& binding : this->commandByKey){
        if(binding.second == command){
            return binding.first;
        }
    }
    throw std::logic_error("command has no key");
}

void KeyBindings::loadFromFile(const std::string& filePath){
    std::ifstream file(filePath);
    if(!file){
        throw std::runtime_error("cannot open file " + filePath);
    }

    std::map<char, Command> loadedBindings;
    std::string line;
    while(std::getline(file, line)){
        std::istringstream lineStream(line);
        std::string commandName;
        if(!(lineStream >> commandName)){
            continue;
        }
        std::string keyText;
        if(!(lineStream >> keyText) || keyText.size() != 1){
            throw std::runtime_error("wrong line format: " + line);
        }

        const Command command = this->findCommandByName(commandName);
        for(auto& binding : loadedBindings){
            if(binding.second == command){
                throw std::runtime_error("command " + commandName + " has several keys");
            }
        }
        if(loadedBindings.count(keyText[0]) > 0){
            throw std::runtime_error("key " + keyText + " is assigned to several commands");
        }
        loadedBindings[keyText[0]] = command;
    }
    if(loadedBindings.size() != COMMAND_INFOS.size()){
        throw std::runtime_error("not all commands have keys");
    }
    this->commandByKey = loadedBindings;
}

Command KeyBindings::getCommand(char key) const{
    if(this->commandByKey.count(key) == 0){
        return Command::UNKNOWN;
    }
    return this->commandByKey.at(key);
}

std::string KeyBindings::describe() const{
    std::string description;
    for(auto& info : COMMAND_INFOS){
        if(!description.empty()){
            description += ", ";
        }
        description += this->findKey(info.command);
        description += " - ";
        description += info.description;
    }
    return description;
}