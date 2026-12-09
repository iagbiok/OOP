#include "teleportation.hpp"
#include "field.hpp"
#include "robot.hpp"

Teleportation::Teleportation() : energyCost{START_ENERGY_COST}, upgradeCount{0} {}

int Teleportation::getUpgradedEnergyCost() const{
    const int upgradedCost = this->energyCost - ENERGY_COST_UPGRADE;
    if(upgradedCost < MIN_ENERGY_COST){
        return MIN_ENERGY_COST;
    }
    return upgradedCost;
}

std::string Teleportation::getName() const{
    return "Teleportation";
}
std::string Teleportation::getDescription() const{
    return this->getName() + ": move to a free cell within " + std::to_string(RANGE) + " cells, cost "
        + std::to_string(this->energyCost);
}
std::string Teleportation::getUpgradeDescription() const{
    return "energy cost " + std::to_string(this->energyCost) + " -> " + std::to_string(this->getUpgradedEnergyCost());
}
int Teleportation::getEnergyCost() const{
    return this->energyCost;
}
int Teleportation::getRange() const{
    return RANGE;
}
int Teleportation::getUpgradeCount() const{
    return this->upgradeCount;
}
bool Teleportation::needsTarget() const{
    return true;
}

bool Teleportation::use(int userId, const Position& target, Field& field, std::vector<Robot>& robots){
    const Position userPosition = field.getRobotPosition(userId);
    if(userPosition.distanceTo(target) > RANGE || !field.isFree(target)){
        return false;
    }
    field.moveRobot(userId, target, robots[userId]);
    return true;
}
void Teleportation::upgrade(){
    this->energyCost = this->getUpgradedEnergyCost();
    ++this->upgradeCount;
}