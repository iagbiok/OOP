#ifndef INFINITE_LEVEL_GENERATOR_HPP
#define INFINITE_LEVEL_GENERATOR_HPP

#include <string>
#include <utility>

#include "battle.hpp"
#include "game_rules.hpp"
#include "random_battle_builder.hpp"
#include "robot.hpp"

class InfiniteLevelGenerator{
private:
    RandomBattleBuilder battleBuilder;

public:
    bool hasLevel(int) const{
        return true;
    }
    Battle generate(int levelIndex, Robot player, const GameRules& rules) const{
        return this->battleBuilder.build(levelIndex, std::move(player), rules);
    }
    std::string getName() const{
        return "infinite";
    }
};

#endif