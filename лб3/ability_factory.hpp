#ifndef ABILITY_FACTORY_HPP
#define ABILITY_FACTORY_HPP

#include <vector>
#include <memory>
#include <string>

#include "ability.hpp"

class AbilityFactory{
public:
    std::vector<std::unique_ptr<Ability>> createAll() const;
    std::unique_ptr<Ability> createEnemyAbility() const;
    std::unique_ptr<Ability> createRestored(const std::string& name, int upgradeCount) const;
};

#endif