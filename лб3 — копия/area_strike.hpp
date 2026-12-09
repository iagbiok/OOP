#ifndef AREA_STRIKE_HPP
#define AREA_STRIKE_HPP

#include "ability.hpp"

class AreaStrike : public Ability{
private:
    static const int START_RADIUS = 1;
    static const int RADIUS_UPGRADE = 1;
    static const int DAMAGE = 15;
    static const int RANGE = 0;
    static const int ENERGY_COST = 10;

    int radius;
    int upgradeCount;

public:
    AreaStrike();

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