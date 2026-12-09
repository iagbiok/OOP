#ifndef FIELD_HPP
#define FIELD_HPP

#include <istream>
#include <ostream>
#include <vector>
#include <memory>

#include "cell.hpp"
#include "position.hpp"

class Field{
private:
    int width;
    int height;
    std::vector<std::vector<Cell>> cells;

    void validateSize() const;
    Cell& cellAt(const Position& position);
    bool findRobot(int robotId, Position& position) const;
    
public:
    static const int MIN_SIZE = 6;
    static const int MAX_SIZE = 20;
    static const int NO_ROBOT = Cell::NO_ROBOT;

    Field(int width, int height);
    explicit Field(std::istream& in);

    void save(std::ostream& out) const;

    int getWidth() const;
    int getHeight() const;
    
    bool isInside(const Position& position) const;
    bool isPassable(const Position& position) const;
    void setPassability(const Position& position, bool passability);

    const Cell& getCell(const Position& position) const;
    void setCellMoveCost(const Position& position, int cost);

    bool isFree(const Position& position) const;
    int getRobotIdAt(const Position& position) const;
    Position getRobotPosition(int robotId) const;
    bool containsRobot(int robotId) const;

    void placeRobot(int robotId, const Position& position);
    void moveRobot(int robotId, const Position& target, Robot& robot);
    void removeRobot(int robotId);

    void addCellStatus(const Position& position, std::unique_ptr<Status> status);
};

#endif