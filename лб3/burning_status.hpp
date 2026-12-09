#ifndef BURNING_STATUS_HPP
#define BURNING_STATUS_HPP

#include <stdexcept>
#include <memory>

#include "robot.hpp"
#include "status.hpp"

class BurningStatus : public Status{
private:
    static const int DAMAGE_PER_TURN = 5;

    int turnsLeft;

public:
    explicit BurningStatus(int turns) : turnsLeft{turns} {
        if(turns <= 0){
            throw std::invalid_argument("turns must be positive");
        }
    }

    std::string getName() const override{
        return "Burning";
    }
    int getStrength() const override{
        return this->turnsLeft;
    }
    std::unique_ptr<Status> clone() const override{
        return std::make_unique<BurningStatus>(*this);
    }
    void merge(const Status& other) override{
        this->turnsLeft += static_cast<const BurningStatus&>(other).turnsLeft;
    }

    bool blocksMovement() const override{
        return false;
    }
    bool blocksAbilities() const override{
        return false;
    }
    void onAbilityAttempt() override{}

    int absorbDamage(int damage) override{
        return damage;
    }
    void onTurnEnd(Robot& robot) override{
        robot.takeDamage(DAMAGE_PER_TURN);
        --this->turnsLeft;
    }
    bool isExpired() const override{
        return this->turnsLeft <= 0;
    }
};

#endif