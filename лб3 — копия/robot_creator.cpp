#include "robot_creator.hpp"

namespace{
    const int PLAYER_INITIAL_HEALTH = 100;
    const int PLAYER_INITIAL_ATTACK = 15;
    const int PLAYER_INITIAL_ENERGY = 50;
    const int PLAYER_EXP_TO_UP = 100;

    const int FRIENDLY_INITIAL_HEALTH = 80;
    const int FRIENDLY_INITIAL_ATTACK = 1;
    const int FRIENDLY_INITIAL_ENERGY = 50;
    const int FRIENDLY_EXP_TO_UP = 100;

    const int ENEMY_INITIAL_HEALTH = 50;
    const int ENEMY_INITIAL_ATTACK = 10;
    const int ENEMY_INITIAL_ENERGY = 30;
    const int ENEMY_EXP_TO_UP = 70;

    const int FIRST_RANK = 1;
}

Robot RobotCreator::createPlayer() const{
    return Robot("Player", PLAYER_INITIAL_HEALTH, PLAYER_INITIAL_ENERGY, PLAYER_INITIAL_ATTACK,
        PLAYER_EXP_TO_UP, true, false);
}
Robot RobotCreator::createFriendly() const{
    return Robot("Friendly", FRIENDLY_INITIAL_HEALTH, FRIENDLY_INITIAL_ENERGY,
        FRIENDLY_INITIAL_ATTACK, FRIENDLY_EXP_TO_UP, false, true);
}
Robot RobotCreator::createEnemy(const std::string& name, int rank) const{
    Robot enemy(name, ENEMY_INITIAL_HEALTH, ENEMY_INITIAL_ENERGY, ENEMY_INITIAL_ATTACK,
        ENEMY_EXP_TO_UP, false, false);
    enemy.raiseRank(rank - FIRST_RANK);
    enemy.addAbility(this->abilityFactory.createEnemyAbility());
    return enemy;
}