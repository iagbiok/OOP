#ifndef HEALING_HPP
#define HEALING_HPP

#include "ability.hpp"

class Healing : public Ability{
private:
    static const int START_HEAL_AMOUNT = 30;
    static const int HEAL_AMOUNT_UPGRADE = 10;
    static const int ENERGY_COST = 10;

    int healAmount;
    int upgradeCount;

public:
    Healing();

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