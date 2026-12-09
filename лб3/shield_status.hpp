#ifndef SHIELD_STATUS_HPP
#define SHIELD_STATUS_HPP

#include <stdexcept>
#include <memory>

#include "status.hpp"

class ShieldStatus : public Status{
private:
    int blockedDamageLeft;

public:
    explicit ShieldStatus(int blockedDamage) : blockedDamageLeft{blockedDamage} {
        if(blockedDamage <= 0){
            throw std::invalid_argument("blockedDamage must be positive");
        }
    }

    std::string getName() const override{
        return "Shield";
    }
    int getStrength() const override{
        return this->blockedDamageLeft;
    }
    std::unique_ptr<Status> clone() const override{
        return std::make_unique<ShieldStatus>(*this);
    }
    void merge(const Status& other) override{
        this->blockedDamageLeft += static_cast<const ShieldStatus&>(other).blockedDamageLeft;
    }

    bool blocksMovement() const override{
        return false;
    }
    bool blocksAbilities() const override{
        return false;
    }
    void onAbilityAttempt() override{}

    int absorbDamage(int damage) override{
        if(damage <= this->blockedDamageLeft){
            this->blockedDamageLeft -= damage;
            return 0;
        }
        const int remainingDamage = damage - this->blockedDamageLeft;
        this->blockedDamageLeft = 0;
        return remainingDamage;
    }
    void onTurnEnd(Robot&) override{}
    bool isExpired() const override{
        return this->blockedDamageLeft <= 0;
    }
};

#endif