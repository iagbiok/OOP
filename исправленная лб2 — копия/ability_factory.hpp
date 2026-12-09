#ifndef ABILITY_FACTORY_HPP
#define ABILITY_FACTORY_HPP

#include <vector>
#include <memory>

#include "ability.hpp"

class AbilityFactory{
public:
    std::vector<std::unique_ptr<Ability>> createAll() const;
    std::unique_ptr<Ability> createEnemyAbility() const;
};

#endif