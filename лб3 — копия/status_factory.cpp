#include <cstdlib>
#include <memory>
#include <stdexcept>

#include "status_factory.hpp"
#include "burning_status.hpp"
#include "overload_status.hpp"
#include "shield_status.hpp"
#include "slow_status.hpp"

namespace{
    const int STATUS_KINDS_COUNT = 4;
 
    const int SLOW_TURNS = 1;
    const int BURNING_TURNS = 3;
    const int SHIELD_BLOCKED_DAMAGE = 20;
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
std::unique_ptr<Status> StatusFactory::create(const std::string& name, int strength) const{
    if(name == "Slow"){
        return std::make_unique<SlowStatus>(strength);
    }
    if(name == "Overload"){
        return std::make_unique<OverloadStatus>();
    }
    if(name == "Burning"){
        return std::make_unique<BurningStatus>(strength);
    }
    if(name == "Shield"){
        return std::make_unique<ShieldStatus>(strength);
    }
    throw std::invalid_argument("Unknown status: " + name);
}