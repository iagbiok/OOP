#ifndef OVERLOAD_STATUS_HPP
#define OVERLOAD_STATUS_HPP
 
#include <memory>

#include "status.hpp"
 
class OverloadStatus : public Status{
private:
    bool active;
 
public:
    OverloadStatus() : active{true} {}
 
    std::string getName() const override{
        return "Overload";
    }
    int getStrength() const override{
        if(this->active){
            return 1;
        }
        return 0;
    }
    std::unique_ptr<Status> clone() const override{
        return std::make_unique<OverloadStatus>(*this);
    }
    void merge(const Status&) override{}
 
    bool blocksMovement() const override{
        return false;
    }
    bool blocksAbilities() const override{
        return this->active;
    }
    void onAbilityAttempt() override{
        this->active = false;
    }

    int absorbDamage(int damage) override{
        return damage;
    }
    void onTurnEnd(Robot&) override{}
    bool isExpired() const override{
        return !this->active;
    }
};
 
#endif