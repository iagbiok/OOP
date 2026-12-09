#include "area_strike.hpp"
#include "field.hpp"
#include "robot.hpp"

#include "overload_status.hpp"

AreaStrike::AreaStrike() : radius{START_RADIUS}, upgradeCount{0} {}

std::string AreaStrike::getName() const{
    return "Area strike";
}
std::string AreaStrike::getDescription() const{
    return this->getName() + ": " + std::to_string(DAMAGE) + " damage to all robots within radius "
        + std::to_string(this->radius) + ", cost " + std::to_string(ENERGY_COST);
}
std::string AreaStrike::getUpgradeDescription() const{
    return "radius " + std::to_string(this->radius) + " -> " + std::to_string(this->radius + RADIUS_UPGRADE);
}
int AreaStrike::getEnergyCost() const{
    return ENERGY_COST;
}
int AreaStrike::getRange() const{
    return RANGE;
}
int AreaStrike::getUpgradeCount() const{
    return this->upgradeCount;
}
bool AreaStrike::needsTarget() const{
    return false;
}

bool AreaStrike::use(int userId, const Position&, Field& field, std::vector<Robot>& robots){
    const Position userPosition = field.getRobotPosition(userId);
    for(int dy = -this->radius; dy <= this->radius; dy++){
        for(int dx = -this->radius; dx <= this->radius; dx++){
            const int otherId = field.getRobotIdAt(Position(userPosition.getX() + dx,
                userPosition.getY() + dy));
            if(otherId != Field::NO_ROBOT && otherId != userId){
                robots[userId].dealDamage(robots[otherId], DAMAGE);
                robots[otherId].addStatus(std::make_unique<OverloadStatus>());
            }
        }
    }
    return true;
}
void AreaStrike::upgrade(){
    this->radius += RADIUS_UPGRADE;
    ++this->upgradeCount;
}