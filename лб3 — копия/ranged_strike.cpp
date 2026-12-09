#include "ranged_strike.hpp"
#include "field.hpp"
#include "robot.hpp"

#include "burning_status.hpp"

RangedStrike::RangedStrike() : damage{START_DAMAGE}, upgradeCount{0} {}

std::string RangedStrike::getName() const{
    return "Ranged strike";
}
std::string RangedStrike::getDescription() const{
    return this->getName() + ": " + std::to_string(this->damage) + " damage to one robot within " +
        std::to_string(RANGE) + " cells, cost " + std::to_string(ENERGY_COST);
}
std::string RangedStrike::getUpgradeDescription() const{
    return "damage " + std::to_string(this->damage) + " -> " +
        std::to_string(this->damage + DAMAGE_UPGRADE);
}
int RangedStrike::getEnergyCost() const{
    return ENERGY_COST;
}
int RangedStrike::getRange() const{
    return RANGE;
}
int RangedStrike::getUpgradeCount() const{
    return this->upgradeCount;
}
bool RangedStrike::needsTarget() const{
    return true;
}

bool RangedStrike::use(int userId, const Position& target, Field& field,
        std::vector<Robot>& robots){
    const Position userPosition = field.getRobotPosition(userId);
    const int targetId = field.getRobotIdAt(target);
    if(targetId == Field::NO_ROBOT || targetId == userId ||
            userPosition.distanceTo(target) > RANGE){
        return false;
    }
    robots[userId].dealDamage(robots[targetId], this->damage);
    robots[targetId].addStatus(std::make_unique<BurningStatus>(BURNING_TURNS));
    return true;
}
void RangedStrike::upgrade(){
    this->damage += DAMAGE_UPGRADE;
    ++this->upgradeCount;
}