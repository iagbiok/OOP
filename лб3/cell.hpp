#ifndef CELL_HPP
#define CELL_HPP

#include <istream>
#include <ostream>
#include <memory>
#include <vector>

#include "robot.hpp"
#include "status.hpp"

class Cell{
private:
    bool passability;
    int moveCost;
    int robotId;
    std::vector<std::unique_ptr<Status>> statuses;

public:
    static const int DEFAULT_MOVE_COST = 1;
    static const int NO_ROBOT = -1;

    explicit Cell(bool passability = true, int moveCost = DEFAULT_MOVE_COST);
    explicit Cell(std::istream& in);

    void save(std::ostream& out) const;

    bool isPassable() const;
    void setPassability(bool passability);

    int getMoveCost() const;
    void setMoveCost(int moveCost);

    bool hasRobot() const;
    int getRobotId() const;
    void setRobotId(int robotId);
    void clearRobot();

    bool hasStatuses() const;
    void addStatus(std::unique_ptr<Status> status);
    void applyStatuses(Robot& robot);
};

#endif