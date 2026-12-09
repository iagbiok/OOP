#include <cstdlib>
#include <memory>
#include <utility>
#include <stdexcept>

#include "cell.hpp"

Cell::Cell(bool passability, int moveCost)
    : passability{passability}, moveCost{moveCost}, robotId{NO_ROBOT}, statuses{} {
    if(moveCost < DEFAULT_MOVE_COST){
        throw std::invalid_argument("moveCost must be >= 1");
    }
}

bool Cell::isPassable() const{
    return this->passability;
}
void Cell::setPassability(bool passability){
    this->passability = passability;
}

int Cell::getMoveCost() const{
    return this->moveCost;
}
void Cell::setMoveCost(int moveCost){
    if(moveCost < DEFAULT_MOVE_COST){
        throw std::invalid_argument("moveCost must be >= 1");
    }
    this->moveCost = moveCost;
}

bool Cell::hasRobot() const{
    return this->robotId != NO_ROBOT;
}
int Cell::getRobotId() const{
    return this->robotId;
}
void Cell::setRobotId(int robotId){
    this->robotId = robotId;
}
void Cell::clearRobot(){
    this->robotId = NO_ROBOT;
}

bool Cell::hasStatuses() const{
    return !this->statuses.empty();
}
void Cell::addStatus(std::unique_ptr<Status> status){
    this->statuses.push_back(std::move(status));
}
void Cell::applyStatuses(Robot& robot){
    if(this->statuses.empty()){
        return;
    }
    for(const auto& status : this->statuses){
        robot.addStatus(status->clone());
    }
    const int removedIndex = std::rand() % static_cast<int>(this->statuses.size());
    this->statuses.erase(this->statuses.begin() + removedIndex);
}