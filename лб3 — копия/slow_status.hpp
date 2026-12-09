#ifndef SLOW_STATUS_HPP
#define SLOW_STATUS_HPP

#include <stdexcept>
#include <memory>
 
#include "status.hpp"

class SlowStatus : public Status{
private:
    int turnsLeft;

public:
    explicit SlowStatus(int turns) : turnsLeft{turns} {
        if(turns <= 0){
            throw std::invalid_argument("Turns must be positive");
        }
    }

    std::string getName() const override{
        return "Slow";
    }
    int getStrength() const override{
        return this->turnsLeft;
    }
    std::unique_ptr<Status> clone() const override{
        return std::make_unique<SlowStatus>(*this);
    }
    void merge(const Status& other) override{
        this->turnsLeft += static_cast<const SlowStatus&>(other).turnsLeft;
    }

    bool blocksMovement() const override{
        return this->turnsLeft > 0;
    }
    bool blocksAbilities() const override{
        return false;
    }
    void onAbilityAttempt() override{}
    
    int absorbDamage(int damage) override{
        return damage;
    }
    void onTurnEnd(Robot&) override{
        --this->turnsLeft;
    }
    bool isExpired() const override{
        return this->turnsLeft <= 0;
    }
};

#endif