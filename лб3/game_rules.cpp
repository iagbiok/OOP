#include <istream>
#include <ostream>
#include <stdexcept>
#include <vector>

#include "game_rules.hpp"

namespace{
    struct ModifierInfo{
        Modifier modifier;
        const char* description;
    };

    const std::vector<ModifierInfo> MODIFIER_INFOS = {
        {Modifier::SINGLE_ABILITY_USE, "only one ability use per turn"},
        {Modifier::RANDOM_STATUS_EACH_TURN, "random status for the player every turn"},
        {Modifier::KEEP_STATUSES, "statuses stay between levels"},
        {Modifier::NO_ABILITY_UPGRADES, "no ability upgrades on rank up"}
    };
}

GameRules::GameRules() : enemyRankBonus{0}, modifiers{} {}
GameRules::GameRules(int enemyRankBonus, const std::vector<Modifier>& modifiers) :
        enemyRankBonus{enemyRankBonus}, modifiers{modifiers} {
    if(enemyRankBonus < 0){
        throw std::invalid_argument("enemyRankBonus must not be negative");
    }
}
GameRules::GameRules(std::istream& in) : enemyRankBonus{0}, modifiers{} {
    int modifierCount = 0;
    in >> this->enemyRankBonus >> modifierCount;
    if(!in || this->enemyRankBonus < 0 || modifierCount < 0 ||
            modifierCount > static_cast<int>(MODIFIER_INFOS.size())){
        throw std::invalid_argument("Invalid game rules data");
    }
    for(int index = 0; index < modifierCount; index++){
        int modifierId = 0;
        if(!(in >> modifierId) || modifierId < 0 ||
                modifierId >= static_cast<int>(MODIFIER_INFOS.size())){
            throw std::invalid_argument("Invalid game rules modifier");
        }
        this->modifiers.push_back(static_cast<Modifier>(modifierId));
    }
}

void GameRules::save(std::ostream& out) const{
    out << this->enemyRankBonus << ' ' << this->modifiers.size();
    for(auto& modifier : this->modifiers){
        out << ' ' << static_cast<int>(modifier);
    }
    out << '\n';
}

int GameRules::getEnemyRankBonus() const{
    return this->enemyRankBonus;
}
bool GameRules::hasModifier(Modifier modifier) const{
    for(auto& existingModifier : this->modifiers){
        if(existingModifier == modifier){
            return true;
        }
    }
    return false;
}
std::string GameRules::describe() const{
    std::string description = "enemy rank +" + std::to_string(this->enemyRankBonus);
    if(this->modifiers.empty()){
        return description + ", no modifiers";
    }
    description += ", modifiers:";
    for(auto& info : MODIFIER_INFOS){
        if(this->hasModifier(info.modifier)){
            description += " [";
            description += info.description;
            description += "]";
        }
    }
    return description;
}