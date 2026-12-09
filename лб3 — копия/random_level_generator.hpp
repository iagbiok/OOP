#ifndef RANDOM_LEVEL_GENERATOR_HPP
#define RANDOM_LEVEL_GENERATOR_HPP

#include <string>
#include <utility>

#include "battle.hpp"
#include "game_rules.hpp"
#include "random_battle_builder.hpp"
#include "robot.hpp"

template<int LevelCount>
class RandomLevelGenerator{
    static_assert(LevelCount > 0, "LevelCount must be positive");
    
private:
    RandomBattleBuilder battleBuilder;

public:
    bool hasLevel(int levelIndex) const{
        return levelIndex < LevelCount;
    }
    Battle generate(int levelIndex, Robot player, const GameRules& rules) const{
        return this->battleBuilder.build(levelIndex, std::move(player), rules);
    }
    std::string getName() const{
        return "random-" + std::to_string(LevelCount);
    }
};

#endif