#ifndef TELEPORTATION_HPP
#define TELEPORTATION_HPP

#include "ability.hpp"

class Teleportation : public Ability{
private:
    static const int START_ENERGY_COST = 20;
    static const int ENERGY_COST_UPGRADE = 5;
    static const int MIN_ENERGY_COST = 5;
    static const int RANGE = 5;

    int energyCost;
    int upgradeCount;

    int getUpgradedEnergyCost() const;

public:
    Teleportation();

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