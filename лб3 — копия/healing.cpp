#include "healing.hpp"
#include "field.hpp"
#include "robot.hpp"

#include "shield_status.hpp"

Healing::Healing() : healAmount{START_HEAL_AMOUNT}, upgradeCount{0} {}

std::string Healing::getName() const{
    return "Healing";
}
std::string Healing::getDescription() const{
    return this->getName() + ": restores " + std::to_string(this->healAmount) + " health, cost "
        + std::to_string(ENERGY_COST);
}
std::string Healing::getUpgradeDescription() const{
    return "healing " + std::to_string(this->healAmount) + " -> "
        + std::to_string(this->healAmount + HEAL_AMOUNT_UPGRADE);
}
int Healing::getEnergyCost() const{
    return ENERGY_COST;
}
int Healing::getRange() const{
    return 0;
}
int Healing::getUpgradeCount() const{
    return this->upgradeCount;
}
bool Healing::needsTarget() const{
    return false;
}

bool Healing::use(int userId, const Position&, Field&, std::vector<Robot>& robots){
    Robot& user = robots[userId];
    const int missingHealth = user.getMaxHealth() - user.getHealth();
    if(this->healAmount > missingHealth){
        user.addStatus(std::make_unique<ShieldStatus>(this->healAmount - missingHealth));
    }
    user.heal(this->healAmount);
    return true;
}
void Healing::upgrade(){
    this->healAmount += HEAL_AMOUNT_UPGRADE;
    ++this->upgradeCount;
}