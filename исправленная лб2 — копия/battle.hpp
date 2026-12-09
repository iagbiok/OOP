#ifndef BATTLE_HPP
#define BATTLE_HPP

#include <memory>
#include <vector>

#include "console_renderer.hpp"
#include "field.hpp"
#include "robot.hpp"

#include "robot_factory.hpp"

#include "ability_factory.hpp"
#include "status_factory.hpp"

class Battle{
private:
    Field field;
    std::vector<Robot> robots;
    std::vector<RobotFactory> factories;
    ConsoleRenderer renderer;
    int turnCounter;
    int playerId;
    std::string message;

    AbilityFactory abilityFactory;
    StatusFactory statusFactory;
 
    int addRobot(Robot robot, const Position& position);
 
    void setupLevel();
    bool playerTurn();
    void enemyTurn();
    void endTurn();
    void processFactories();
 
    bool isLevelComplete() const;
    void render() const;
    void removeDeadFromField();
 
    void takeEnemyTurn(int enemyId);
    bool tryMovePlayer(int dx, int dy);

    void generateCellStatuses();

    Robot createEnemy(const std::string& name) const;
    void addMessage(const std::string& text);

    int readChoice(int optionCount);
    void chooseStartingAbility();
    void chooseRankUpReward();
    void playerUseAbility();
    bool useAbility(int userId, int abilityIndex, const Position& target);
    void useEnemyAbility(int enemyId);
    Position findCellClosestToPlayer(const Position& origin, int range) const;

public:
    Battle(int fieldWidth, int fieldHeight);

    void run();
};

#endif