#include <istream>
#include <ostream>
#include <stdexcept>

#include "robot_factory.hpp"

RobotFactory::RobotFactory(const Position& topLeft, int spawnInterval) : topLeft{topLeft},
        spawnInterval{spawnInterval} {
    if(spawnInterval <= 0){
        throw std::invalid_argument("spawnInterval must be positive");
    }
}

RobotFactory::RobotFactory(std::istream& in) : topLeft{}, spawnInterval{0} {
    int x = 0;
    int y = 0;
    in >> x >> y >> this->spawnInterval;
    if(!in || this->spawnInterval <= 0){
        throw std::invalid_argument("Invalid robot factory data");
    }
    this->topLeft = Position(x, y);
}

void RobotFactory::save(std::ostream& out) const{
    out << this->topLeft.getX() << ' ' << this->topLeft.getY() << ' '
        << this->spawnInterval << '\n';
}

Position RobotFactory::getTopLeft() const{
    return this->topLeft;
}

std::vector<Position> RobotFactory::getOccupiedCells() const{
    const int x = this->topLeft.getX();
    const int y = this->topLeft.getY();
    return {Position(x, y), Position(x + 1, y), Position(x, y + 1), Position(x + 1, y + 1)};
}

std::vector<Position> RobotFactory::getSpawnCandidates() const{
    const int x = this->topLeft.getX();
    const int y = this->topLeft.getY();
    return
        {Position(x - 1, y - 1), Position(x, y - 1), Position(x + 1, y - 1), Position(x + 2, y - 1),
        Position(x - 1, y), Position(x + 2, y), Position(x - 1, y + 1), Position(x + 2, y + 1),
        Position(x - 1, y + 2), Position(x, y + 2), Position(x + 1, y + 2), Position(x + 2, y + 2)};
}

int RobotFactory::getSpawnInterval() const{
    return this->spawnInterval;
}

bool RobotFactory::shouldSpawn(int turn) const{
    return turn % this->spawnInterval == 0;
}