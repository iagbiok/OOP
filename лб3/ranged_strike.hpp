#ifndef RANGED_STRIKE_HPP
#define RANGED_STRIKE_HPP

#include "ability.hpp"

class RangedStrike : public Ability{
private:
    static const int START_DAMAGE = 20;
    static const int DAMAGE_UPGRADE = 10;
    static const int RANGE = 3;
    static const int ENERGY_COST = 15;

    static constexpr int BURNING_TURNS = 3;

    int damage;
    int upgradeCount;

public:
    RangedStrike();

    std::string getName() const override;
    std::string getDescription() const override;
    std::string getUpgradeDescription() const override;
    int getEnergyCost() const override;
    int getRange() const override;
    int getUpgradeCount() const override;
    bool needsTarget() const override;

    bool use(int userId, const Position& target, Field& field, std::vector<Robot>& robots) override;
    void upgrade() override;
};

#endif