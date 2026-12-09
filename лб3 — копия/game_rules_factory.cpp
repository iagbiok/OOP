#include <cstdlib>
#include <stdexcept>
#include <vector>

#include "game_rules_factory.hpp"

namespace{
    struct DifficultyInfo{
        const char* name;
        int enemyRankBonus;
        int modifierCount;
    };

    const std::vector<DifficultyInfo> DIFFICULTY_INFOS = {
        {"Easy", 0, 0},
        {"Normal", 1, 1},
        {"Hard", 2, 2}
    };

    const std::vector<Modifier> ALL_MODIFIERS = {
        Modifier::SINGLE_ABILITY_USE,
        Modifier::RANDOM_STATUS_EACH_TURN,
        Modifier::KEEP_STATUSES,
        Modifier::NO_ABILITY_UPGRADES
    };
}

std::vector<std::string> GameRulesFactory::getDifficultyNames() const{
    std::vector<std::string> names;
    for(auto& info : DIFFICULTY_INFOS){
        names.push_back(info.name);
    }
    return names;
}

GameRules GameRulesFactory::create(int difficultyIndex) const{
    if(difficultyIndex < 0 || difficultyIndex >= static_cast<int>(DIFFICULTY_INFOS.size())){
        throw std::out_of_range("Difficulty index is out of range");
    }
    const DifficultyInfo& info = DIFFICULTY_INFOS[difficultyIndex];

    std::vector<Modifier> available = ALL_MODIFIERS;
    std::vector<Modifier> chosen;
    for(int index = 0; index < info.modifierCount; index++){
        const int position = std::rand() % static_cast<int>(available.size());
        chosen.push_back(available[position]);
        available.erase(available.begin() + position);
    }
    return GameRules(info.enemyRankBonus, chosen);
}