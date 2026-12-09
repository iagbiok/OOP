#ifndef ROBOT_CREATOR_HPP
#define ROBOT_CREATOR_HPP

#include <string>

#include "ability_factory.hpp"
#include "robot.hpp"

class RobotCreator{
private:
    AbilityFactory abilityFactory;

public:
    Robot createPlayer() const;
    Robot createFriendly() const;
    Robot createEnemy(const std::string& name, int rank) const;
};

#endif