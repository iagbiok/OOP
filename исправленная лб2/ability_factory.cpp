#include <cstdlib>
#include <memory>
 
#include "ability_factory.hpp"
#include "area_strike.hpp"
#include "healing.hpp"
#include "ranged_strike.hpp"
#include "teleportation.hpp"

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