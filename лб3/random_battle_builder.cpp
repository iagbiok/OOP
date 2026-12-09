#include <algorithm>
#include <cstdlib>
#include <utility>
#include <vector>

#include "random_battle_builder.hpp"

namespace{
    const int MIN_FIELD_SIZE = 8;
    const int MAX_FIELD_SIZE = 14;

    const int PLAYER_START_X = 0;
    const int PLAYER_START_Y = 0;
    const int FRIENDLY_START_X = 1;
    const int FRIENDLY_START_Y = 0;

    const int FACTORY_SIZE = 2;
    const int FACTORY_BORDER_MARGIN = 2;
    const int FACTORY_BLOCK_DISTANCE = 0;
    const int FACTORY_RING_DISTANCE = 1;

    const int ENEMY_COUNT = 3;
    const int MIN_ENEMY_DISTANCE = 4;

    const int PERCENT = 100;
    const int OBSTACLE_CHANCE = 12;
    const int DOUBLE_COST_CHANCE = 8;
    const int TRIPLE_COST_CHANCE = 4;
    const int DOUBLE_MOVE_COST = 2;
    const int TRIPLE_MOVE_COST = 3;

    const int BASE_STATUS_CHANCE = 30;
    const int STATUS_CHANCE_PER_LEVEL = 5;
    const int MAX_STATUS_CHANCE = 80;
    const int TWO_STATUSES_DIVIDER = 4;
    const int ONE_STATUS = 1;
    const int TWO_STATUSES = 2;

    const int FIRST_ENEMY_RANK = 1;
}

int RandomBattleBuilder::randomInRange(int minValue, int maxValue) const{
    return minValue + std::rand() % (maxValue - minValue + 1);
}
bool RandomBattleBuilder::isNearFactory(const Position& position, const Position& factoryTopLeft,
        int distance) const{
    return position.getX() >= factoryTopLeft.getX() - distance
        && position.getX() < factoryTopLeft.getX() + FACTORY_SIZE + distance
        && position.getY() >= factoryTopLeft.getY() - distance
        && position.getY() < factoryTopLeft.getY() + FACTORY_SIZE + distance;
}
bool RandomBattleBuilder::hasImpassableNeighbor(const Field& field, const Position& position) const{
    for(int dy = -1; dy <= 1; dy++){
        for(int dx = -1; dx <= 1; dx++){
            const Position neighbor(position.getX() + dx, position.getY() + dy);
            if(neighbor != position && field.isInside(neighbor) && !field.isPassable(neighbor)){
                return true;
            }
        }
    }
    return false;
}

void RandomBattleBuilder::generateTerrain(Field& field, const Position& factoryTopLeft) const{
    const Position playerStart(PLAYER_START_X, PLAYER_START_Y);
    for(int y = 0; y < field.getHeight(); y++){
        for(int x = 0; x < field.getWidth(); x++){
            const Position position(x, y);
            if(position.distanceTo(playerStart) <= 1 ||
                    this->isNearFactory(position, factoryTopLeft, FACTORY_RING_DISTANCE)){
                continue;
            }

            const int roll = std::rand() % PERCENT;
            if(roll < OBSTACLE_CHANCE){
                if(!this->hasImpassableNeighbor(field, position)){
                    field.setPassability(position, false);
                }
            }else if(roll < OBSTACLE_CHANCE + DOUBLE_COST_CHANCE){
                field.setCellMoveCost(position, DOUBLE_MOVE_COST);
            }else if(roll < OBSTACLE_CHANCE + DOUBLE_COST_CHANCE + TRIPLE_COST_CHANCE){
                field.setCellMoveCost(position, TRIPLE_MOVE_COST);
            }
        }
    }
}
void RandomBattleBuilder::generateCellStatuses(Field& field, const Position& factoryTopLeft,
        int levelIndex) const{
    const int statusChance = std::min(MAX_STATUS_CHANCE,
        BASE_STATUS_CHANCE + levelIndex * STATUS_CHANCE_PER_LEVEL);
    const int twoStatusesChance = statusChance / TWO_STATUSES_DIVIDER;

    for(int y = 0; y < field.getHeight(); y++){
        for(int x = 0; x < field.getWidth(); x++){
            const Position position(x, y);
            if(!field.isPassable(position) ||
                    this->isNearFactory(position, factoryTopLeft, FACTORY_BLOCK_DISTANCE)){
                continue;
            }

            const int roll = std::rand() % PERCENT;
            int statusCount = 0;
            if(roll < twoStatusesChance){
                statusCount = TWO_STATUSES;
            }else if(roll < statusChance){
                statusCount = ONE_STATUS;
            }
            for(int index = 0; index < statusCount; index++){
                field.addCellStatus(position, this->statusFactory.createRandom());
            }
        }
    }
}
std::vector<Position> RandomBattleBuilder::chooseEnemyPositions(const Field& field,
        const Position& factoryTopLeft) const{
    const Position playerStart(PLAYER_START_X, PLAYER_START_Y);
    std::vector<Position> candidates;
    for(int y = 0; y < field.getHeight(); y++){
        for(int x = 0; x < field.getWidth(); x++){
            const Position position(x, y);
            if(field.isPassable(position) && !this->isNearFactory(position,
                    factoryTopLeft, FACTORY_BLOCK_DISTANCE) &&
                    position.distanceTo(playerStart) >= MIN_ENEMY_DISTANCE){
                candidates.push_back(position);
            }
        }
    }

    std::vector<Position> enemyPositions;
    while(static_cast<int>(enemyPositions.size()) < ENEMY_COUNT && !candidates.empty()){
        const int index = std::rand() % static_cast<int>(candidates.size());
        enemyPositions.push_back(candidates[index]);
        candidates.erase(candidates.begin() + index);
    }
    return enemyPositions;
}

Battle RandomBattleBuilder::build(int levelIndex, Robot player, const GameRules& rules) const{
    const int width = this->randomInRange(MIN_FIELD_SIZE, MAX_FIELD_SIZE);
    const int height = this->randomInRange(MIN_FIELD_SIZE, MAX_FIELD_SIZE);
    Field field(width, height);

    const Position factoryTopLeft(
        this->randomInRange(FACTORY_BORDER_MARGIN, width - FACTORY_BORDER_MARGIN - FACTORY_SIZE),
        this->randomInRange(FACTORY_BORDER_MARGIN, height - FACTORY_BORDER_MARGIN - FACTORY_SIZE));
    this->generateTerrain(field, factoryTopLeft);
    this->generateCellStatuses(field, factoryTopLeft, levelIndex);
    const std::vector<Position> enemyPositions = this->chooseEnemyPositions(field, factoryTopLeft);

    Battle battle(std::move(field), std::move(player), Position(PLAYER_START_X, PLAYER_START_Y),
        FIRST_ENEMY_RANK + levelIndex, rules);
    battle.addFriendly(Position(FRIENDLY_START_X, FRIENDLY_START_Y));
    battle.addFactory(factoryTopLeft);
    for(auto& position : enemyPositions){
        battle.addEnemy(position);
    }
    return battle;
}