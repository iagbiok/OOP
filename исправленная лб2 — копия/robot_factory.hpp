#ifndef ROBOT_FACTORY_HPP
#define ROBOT_FACTORY_HPP

#include <vector>

#include "position.hpp"

class RobotFactory{
private:
    Position topLeft;
    int spawnInterval;

public:
    RobotFactory(const Position& topLeft, int spawnInterval);

    Position getTopLeft() const;
    std::vector<Position> getOccupiedCells() const;
    std::vector<Position> getSpawnCandidates() const;
    int getSpawnInterval() const;

    bool shouldSpawn(int turn) const;
};

#endif