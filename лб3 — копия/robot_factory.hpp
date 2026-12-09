#ifndef ROBOT_FACTORY_HPP
#define ROBOT_FACTORY_HPP

#include <istream>
#include <ostream>
#include <vector>

#include "position.hpp"

class RobotFactory{
private:
    Position topLeft;
    int spawnInterval;

public:
    RobotFactory(const Position& topLeft, int spawnInterval);
    explicit RobotFactory(std::istream& in);

    void save(std::ostream& out) const;

    Position getTopLeft() const;
    std::vector<Position> getOccupiedCells() const;
    std::vector<Position> getSpawnCandidates() const;
    int getSpawnInterval() const;

    bool shouldSpawn(int turn) const;
};

#endif