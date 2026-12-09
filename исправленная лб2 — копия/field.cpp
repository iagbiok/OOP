#include <stdexcept>
#include <utility>

#include "field.hpp"

Field::Field(int width, int height) : width{width}, height{height}, cells{} {
    if(width < MIN_SIZE || width > MAX_SIZE){
        throw std::invalid_argument("Field width is out of allowed range");
    }
    if(height < MIN_SIZE || height > MAX_SIZE){
        throw std::invalid_argument("Field height is out of allowed range");
    }

    this->cells.resize(height);
    for(auto& row : this->cells){
        row.resize(width);
    }
}

Cell& Field::cellAt(const Position& position){
    return this->cells[position.getY()][position.getX()];
}
bool Field::findRobot(int robotId, Position& position) const{
    for(int y = 0; y < this->height; y++){
        for(int x = 0; x < this->width; x++){
            if(this->cells[y][x].getRobotId() == robotId){
                position = Position(x, y);
                return true;
            }
        }
    }
    return false;
}

int Field::getWidth() const{
    return this->width;
}
int Field::getHeight() const{
    return this->height;
}
    
bool Field::isInside(const Position& position) const{
    return position.getX() >= 0 && position.getX() < this->width && position.getY() >= 0 && position.getY() < this->height;
}
bool Field::isPassable(const Position& position) const{
    if(this->isInside(position)){
        return this->cells[position.getY()][position.getX()].isPassable();
    }
    return false;
}
void Field::setPassability(const Position& position, bool passability){
    if(!isInside(position)){
        throw std::out_of_range("Position is outside the field");
    }
    this->cells[position.getY()][position.getX()].setPassability(passability);
}

const Cell& Field::getCell(const Position& position) const{
    if(!isInside(position)){
        throw std::out_of_range("Position is outside the field");
    }
    return this->cells[position.getY()][position.getX()];
}
void Field::setCellMoveCost(const Position& position, int cost){
    if(!isInside(position)){
        throw std::out_of_range("Position is outside the field");
    }
    this->cells[position.getY()][position.getX()].setMoveCost(cost);
}

bool Field::isFree(const Position& position) const{
    return this->isPassable(position) && !this->cells[position.getY()][position.getX()].hasRobot();
}
int Field::getRobotIdAt(const Position& position) const{
    if(!this->isInside(position)){
        return NO_ROBOT;
    }
    return this->cells[position.getY()][position.getX()].getRobotId();
}
Position Field::getRobotPosition(int robotId) const{
    Position position;
    if(!this->findRobot(robotId, position)){
        throw std::out_of_range("Robot is not on the field");
    }
    return position;
}

void Field::placeRobot(int robotId, const Position& position){
    if(robotId == NO_ROBOT){
        throw std::invalid_argument("Invalid robot id");
    }
    if(!this->isInside(position)){
        throw std::out_of_range("Position is outside the field");
    }
    if(!this->isFree(position)){
        throw std::invalid_argument("Cell is not free");
    }
    this->cellAt(position).setRobotId(robotId);
}
void Field::moveRobot(int robotId, const Position& target, Robot& robot){
    const Position current = this->getRobotPosition(robotId);
    if(!this->isInside(target)){
        throw std::out_of_range("Position is outside the field");
    }
    if(!this->isFree(target)){
        throw std::invalid_argument("Cell is not free");
    }
    this->cellAt(current).clearRobot();
    this->cellAt(target).setRobotId(robotId);
    this->cellAt(target).applyStatuses(robot);
}
void Field::removeRobot(int robotId){
    Position position;
    if(this->findRobot(robotId, position)){
        this->cellAt(position).clearRobot();
    }
}

void Field::addCellStatus(const Position& position, std::unique_ptr<Status> status){
    if(!isInside(position)){
        throw std::out_of_range("Position is outside the field");
    }
    this->cellAt(position).addStatus(std::move(status));
}