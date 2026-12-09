#ifndef GAME_RULES_FACTORY_HPP
#define GAME_RULES_FACTORY_HPP

#include <string>
#include <vector>

#include "game_rules.hpp"

class GameRulesFactory{
public:
    std::vector<std::string> getDifficultyNames() const;
    GameRules create(int difficultyIndex) const;
};

#endif