#ifndef SAVE_SYSTEM_HPP
#define SAVE_SYSTEM_HPP

#include <string>

#include "battle.hpp"

class SaveSystem{
private:
    std::string filePath;

public:
    explicit SaveSystem(const std::string& filePath);

    void save(const std::string& modeName, int levelIndex, const Battle& battle) const;
    Battle load(const std::string& modeName, int& levelIndex) const;
};

#endif