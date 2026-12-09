#ifndef STATUS_HPP
#define STATUS_HPP
 
#include <string>
#include <memory>

class Robot;

class Status{
public:
    virtual ~Status() = default;

    virtual std::string getName() const = 0;
    virtual int getStrength() const = 0;
    virtual std::unique_ptr<Status> clone() const = 0;
    virtual void merge(const Status& other) = 0;

    virtual bool blocksMovement() const = 0;
    virtual bool blocksAbilities() const = 0;
    virtual void onAbilityAttempt() = 0;

    virtual int absorbDamage(int damage) = 0;
    virtual void onTurnEnd(Robot& robot) = 0;
    virtual bool isExpired() const = 0;
};

#endif