#ifndef RANDOM_BATTLE_BUILDER_HPP
#define RANDOM_BATTLE_BUILDER_HPP

#include "battle.hpp"
#include "field.hpp"
#include "game_rules.hpp"
#include "position.hpp"
#include "robot.hpp"
#include "status_factory.hpp"

class RandomBattleBuilder{
private:
    StatusFactory statusFactory;

    int randomInRange(int minValue, int maxValue) const;
    bool isNearFactory(const Position& position, const Position& factoryTopLeft,
        int distance) const;
    bool hasImpassableNeighbor(const Field& field, const Position& position) const;

    void generateTerrain(Field& field, const Position& factoryTopLeft) const;
    void generateCellStatuses(Field& field, const Position& factoryTopLeft, int levelIndex) const;
    std::vector<Position> chooseEnemyPositions(const Field& field,
        const Position& factoryTopLeft) const;

public:
    Battle build(int levelIndex, Robot player, const GameRules& rules) const;
};

#endif