#include <cstdlib>
#include <iomanip>
#include <istream>
#include <memory>
#include <ostream>
#include <string>
#include <utility>
#include <stdexcept>

#include "cell.hpp"
#include "status_factory.hpp"

Cell::Cell(bool passability, int moveCost) :
        passability{passability}, moveCost{moveCost}, robotId{NO_ROBOT}, statuses{} {
    if(moveCost < DEFAULT_MOVE_COST){
        throw std::invalid_argument("moveCost must be >= 1");
    }
}

Cell::Cell(std::istream& in) : passability{true}, moveCost{DEFAULT_MOVE_COST},
        robotId{NO_ROBOT}, statuses{} {
    int savedPassability = 0;
    int statusCount = 0;
    in >> savedPassability >> this->moveCost >> this->robotId >> statusCount;
    if(!in || this->moveCost < DEFAULT_MOVE_COST || this->robotId < NO_ROBOT || statusCount < 0){
        throw std::invalid_argument("Invalid cell data");
    }
    this->passability = (savedPassability != 0);

    const StatusFactory statusFactory;
    for(int index = 0; index < statusCount; index++){
        std::string statusName;
        int strength = 0;
        if(!(in >> std::quoted(statusName) >> strength)){
            throw std::invalid_argument("Invalid cell status data");
        }
        this->statuses.push_back(statusFactory.create(statusName, strength));
    }
}

void Cell::save(std::ostream& out) const{
    if(this->passability){
        out << 1;
    }else{
        out << 0;
    }
    out << ' ' << this->moveCost << ' ' << this->robotId << ' ' << this->statuses.size();
    for(auto& status : this->statuses){
        out << ' ' << std::quoted(status->getName()) << ' ' << status->getStrength();
    }
    out << '\n';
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
    for(auto& status : this->statuses){
        robot.addStatus(status->clone());
    }
    const int removedIndex = std::rand() % static_cast<int>(this->statuses.size());
    this->statuses.erase(this->statuses.begin() + removedIndex);
}