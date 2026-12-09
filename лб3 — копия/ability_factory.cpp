#include <cstdlib>
#include <memory>
#include <stdexcept>
 
#include "ability_factory.hpp"
#include "area_strike.hpp"
#include "healing.hpp"
#include "ranged_strike.hpp"
#include "teleportation.hpp"

namespace{
    const int MAX_RESTORED_UPGRADES = 50;
}

std::vector<std::unique_ptr<Ability>> AbilityFactory::createAll() const{
    std::vector<std::unique_ptr<Ability>> abilities;
    abilities.push_back(std::make_unique<AreaStrike>());
    abilities.push_back(std::make_unique<RangedStrike>());
    abilities.push_back(std::make_unique<Healing>());
    abilities.push_back(std::make_unique<Teleportation>());
    return abilities;
}
std::unique_ptr<Ability> AbilityFactory::createEnemyAbility() const{
    if(std::rand() % 2 == 0){
        return std::make_unique<Healing>();
    }
    return std::make_unique<Teleportation>();
}
std::unique_ptr<Ability> AbilityFactory::createRestored(const std::string& name,
        int upgradeCount) const{
    if(upgradeCount < 0 || upgradeCount > MAX_RESTORED_UPGRADES){
        throw std::invalid_argument("Wrong upgrade count of ability " + name);
    }
    std::vector<std::unique_ptr<Ability>> abilities = this->createAll();
    for(auto& ability : abilities){
        if(ability->getName() == name){
            for(int upgrade = 0; upgrade < upgradeCount; upgrade++){
                ability->upgrade();
            }
            return std::move(ability);
        }
    }
    throw std::invalid_argument("Unknown ability: " + name);
}