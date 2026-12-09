#include <cstdlib>
#include <memory>

#include "status_factory.hpp"
#include "burning_status.hpp"
#include "overload_status.hpp"
#include "shield_status.hpp"
#include "slow_status.hpp"

namespace{
    constexpr int STATUS_KINDS_COUNT = 4;
 
    constexpr int SLOW_TURNS = 1;
    constexpr int BURNING_TURNS = 3;
    constexpr int SHIELD_BLOCKED_DAMAGE = 20;
}

std::unique_ptr<Status> StatusFactory::createRandom() const{
    switch(std::rand() % STATUS_KINDS_COUNT){
    case 0:
        return std::make_unique<SlowStatus>(SLOW_TURNS);
    case 1:
        return std::make_unique<OverloadStatus>();
    case 2:
        return std::make_unique<BurningStatus>(BURNING_TURNS);
    default:
        return std::make_unique<ShieldStatus>(SHIELD_BLOCKED_DAMAGE);
    }
}