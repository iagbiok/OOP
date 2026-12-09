#ifndef ABILITY_HPP
#define ABILITY_HPP

#include <string>
#include <vector>

#include "position.hpp"

class Field;
class Robot;

class Ability{
public:
    virtual ~Ability() = default;

    virtual std::string getName() const = 0;
    virtual std::string getDescription() const = 0;
    virtual std::string getUpgradeDescription() const = 0;

    virtual int getEnergyCost() const = 0;
    virtual int getRange() const = 0;
    virtual int getUpgradeCount() const = 0;
    virtual bool needsTarget() const = 0;

    virtual bool use(int userId, const Position& target, Field& field,
        std::vector<Robot>& robots) = 0;
    virtual void upgrade() = 0;
};

#endif