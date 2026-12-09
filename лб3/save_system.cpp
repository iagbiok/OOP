#include <fstream>
#include <iomanip>
#include <stdexcept>

#include "save_system.hpp"

namespace{
    const std::string SAVE_SIGNATURE = "ROBOT_BATTLE_SAVE";
}

SaveSystem::SaveSystem(const std::string& filePath) : filePath{filePath} {}

void SaveSystem::save(const std::string& modeName, int levelIndex, const Battle& battle) const{
    std::ofstream file(this->filePath);
    if(!file){
        throw std::runtime_error("cannot open file " + this->filePath + " for writing");
    }
    file << SAVE_SIGNATURE << '\n' << std::quoted(modeName) << ' '
        << levelIndex << '\n';
    battle.save(file);
    if(!file){
        throw std::runtime_error("cannot write to file " + this->filePath);
    }
}

Battle SaveSystem::load(const std::string& modeName, int& levelIndex) const{
    std::ifstream file(this->filePath);
    if(!file){
        throw std::runtime_error("save file " + this->filePath + " is not found");
    }

    std::string signature;
    std::string savedModeName;
    int savedLevelIndex = 0;
    file >> signature >> std::quoted(savedModeName) >> savedLevelIndex;
    if(!file || signature != SAVE_SIGNATURE || savedLevelIndex < 0){
        throw std::invalid_argument("file is not a valid save");
    }
    if(savedModeName != modeName){
        throw std::invalid_argument("save belongs to another game mode (" + savedModeName + ")");
    }

    Battle battle(file);
    levelIndex = savedLevelIndex;
    return battle;
}