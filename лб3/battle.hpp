#ifndef BATTLE_HPP
#define BATTLE_HPP

#include <istream>
#include <ostream>
#include <memory>
#include <string>
#include <vector>

#include "ability_factory.hpp"
#include "field.hpp"
#include "game_rules.hpp"
#include "position.hpp"
#include "robot.hpp"
#include "robot_creator.hpp"
#include "robot_factory.hpp"
#include "status_factory.hpp"

class Battle{
private:
    static const int PLAYER_ID = 0;

    Field field;
    std::vector<Robot> robots;
    std::vector<RobotFactory> factories;
    int turnCounter;
    int enemyRank;
    std::string message;
    GameRules rules;
    bool abilityUsedThisTurn;

    RobotCreator robotCreator;
    AbilityFactory abilityFactory;
    StatusFactory statusFactory;

    int addRobot(Robot robot, const Position& position);
    void spawnEnemy(const std::string& name, const Position& position);
    void validateLoadedState() const;

    void enemyTurn();
    void endTurn();
    void processFactories();
    void removeDeadFromField();

    void takeEnemyTurn(int enemyId);
    bool useAbility(int userId, int abilityIndex, const Position& target);
    void useEnemyAbility(int enemyId);
    Position findCellClosestToPlayer(const Position& origin, int range) const;
    std::vector<std::unique_ptr<Ability>> getLearnableAbilities() const;

public:
    Battle(Field field, Robot player, const Position& playerPosition, int enemyRank,
        const GameRules& rules);
    explicit Battle(std::istream& in);

    void save(std::ostream& out) const;

    void addFriendly(const Position& position);
    void addEnemy(const Position& position);
    void addFactory(const Position& topLeft);

    const Field& getField() const;
    const std::vector<Robot>& getRobots() const;
    const std::vector<RobotFactory>& getFactories() const;
    const Robot& getPlayer() const;
    const std::string& getMessage() const;
    const GameRules& getRules() const;
    void addMessage(const std::string& text);
    void clearMessage();

    bool isComplete() const;
    bool isPlayerAlive() const;
    Robot releasePlayer();

    bool movePlayer(int dx, int dy);
    std::vector<std::string> getPlayerAbilityDescriptions() const;
    bool doesPlayerAbilityNeedTarget(int abilityIndex) const;
    void usePlayerAbility(int abilityIndex, const Position& targetOffset);
    void finishPlayerTurn();

    bool consumePlayerRankUp();
    std::vector<std::string> getRankUpOptions() const;
    void applyRankUpChoice(int choice);
};

#endif