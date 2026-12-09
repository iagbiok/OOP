#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <memory>
#include <utility>
#include <iostream>
#include <limits>

#include "battle.hpp"

namespace{
    constexpr int START_X_PLAYER_POINT = 0;
    constexpr int START_Y_PLAYER_POINT = 0;

    constexpr int START_X_FACTORY_POINT = 2;
    constexpr int START_Y_FACTORY_POINT = 2;

    constexpr int START_X_FRIENDLY_POINT = 1;
    constexpr int START_Y_FRIENDLY_POINT = 0;

    constexpr int PLAYER_INITIAL_HEALTH = 100;
    constexpr int PLAYER_INITIAL_ATTACK = 15;
    constexpr int PLAYER_INITIAL_ENERGY = 50;
    constexpr int PLAYER_EXP_TO_UP = 100;

    constexpr int FRIENDLY_INITIAL_HEALTH = 80;
    constexpr int FRIENDLY_INITIAL_ATTACK = 1;
    constexpr int FRIENDLY_INITIAL_ENERGY = 50;
    constexpr int FRIENDLY_EXP_TO_UP = 100;

    constexpr int ENEMY_INITIAL_HEALTH = 50;
    constexpr int ENEMY_INITIAL_ATTACK = 10;
    constexpr int ENEMY_INITIAL_ENERGY = 30;
    constexpr int ENEMY_EXP_TO_UP = 70;

    constexpr int ENERGY_RESTORE_PER_TURN = 5;

    constexpr int START_TURN = 0;
    constexpr int DOUBLE_MOVE_COST = 2;
    constexpr int TRIPLE_MOVE_COST = 3;

    constexpr int FACTORIES_INTERVAL = 3;

    constexpr int PERCENT = 100;
    constexpr int NO_STATUS_CELL_CHANCE = 70;
    constexpr int ONE_STATUS_CELL_CHANCE = 22;
    constexpr int ONE_STATUS = 1;
    constexpr int TWO_STATUSES = 2;
}

Battle::Battle(int fieldWidth, int fieldHeight) : field{fieldWidth, fieldHeight},
    robots{}, factories{}, renderer{}, turnCounter{START_TURN}, playerId{Field::NO_ROBOT}, message{} {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
    }    

void Battle::render() const{
    this->renderer.render(this->field, this->robots, this->factories, this->message);
}

int Battle::addRobot(Robot robot, const Position& position){
    this->robots.push_back(std::move(robot));
    const int id = static_cast<int>(this->robots.size()) - 1;
    this->field.placeRobot(id, position);
    return id;
}
void Battle::removeDeadFromField(){
    for(std::size_t id = 0; id < this->robots.size(); id++){
        if(!this->robots[id].ifAlive()){
            this->field.removeRobot(static_cast<int>(id));
        }
    }
}

bool Battle::isLevelComplete() const{
    if(this->playerId == Field::NO_ROBOT || !this->robots[this->playerId].ifAlive()){
        return true;
    }
    for(const auto& robot : this->robots){
        if(!robot.ifPlayer() && !robot.ifFriendly() && robot.ifAlive()){
            return false;
        }
    }
    return true;
}
void Battle::takeEnemyTurn(int enemyId){
    Robot& enemy = this->robots[enemyId];
    Robot& player = this->robots[this->playerId];

    this->useEnemyAbility(enemyId);

    if(!enemy.canMove()){
        return;
    }
 
    const Position enemyPos = this->field.getRobotPosition(enemyId);
    const Position playerPos = this->field.getRobotPosition(this->playerId);
 
    const int dx = playerPos.getX() - enemyPos.getX();
    const int dy = playerPos.getY() - enemyPos.getY();
    if(std::abs(dx) + std::abs(dy) == 1){
        enemy.interact(player);
        if(!this->message.empty()){
            this->message += "; ";
        }
        this->message += enemy.getName() + " attacks " + player.getName();
        this->removeDeadFromField();
        return;
    }

    int stepX = 0;
    if(dx > 0){
        stepX = 1;
    }else if(dx < 0){
        stepX = -1;
    }
    int stepY = 0;
    if(dy > 0){
        stepY = 1;
    }else if(dy < 0){
        stepY = -1;
    }

    if(stepX != 0){
        const Position target(enemyPos.getX() + stepX, enemyPos.getY());
        if(this->field.isFree(target)){
            this->field.moveRobot(enemyId, target, enemy);
            return;
        }
    }
    if(stepY != 0){
        const Position target(enemyPos.getX(), enemyPos.getY() + stepY);
        if(this->field.isFree(target)){
            this->field.moveRobot(enemyId, target, enemy);
            return;
        }
    }
}
bool Battle::tryMovePlayer(int dx, int dy){
    Robot& player = this->robots[this->playerId];
    if(!player.ifAlive()){
        return true;
    }

    if(!player.canMove()){
        this->message = "You are slowed and cannot move!";
        return false;
    }

    const Position current = this->field.getRobotPosition(this->playerId);
    const Position target(current.getX() + dx, current.getY() + dy);
    if(!this->field.isInside(target)){
        this->message = "Cannot move outside the field";
        return false;
    }
    
    const int otherId = this->field.getRobotIdAt(target);
    if(otherId != Field::NO_ROBOT){
        Robot& other = this->robots[otherId];
        player.interact(other);
        this->message = player.getName() + " interacts with " + other.getName();
        this->removeDeadFromField();
        return true;
    }
    if(!this->field.isPassable(target)){
        this->message = "Cell is impassable";
        return false;
    }
 
    const int cost = this->field.getCell(target).getMoveCost();
    if(!player.spendMovementPoints(cost)){
        this->message = "Not enough movement points";
        return false;
    }
 
    this->field.moveRobot(this->playerId, target, player);
    return false;
}

void Battle::setupLevel(){
    const int lastX = this->field.getWidth() - 1;
    const int lastY = this->field.getHeight() - 1;
 
    this->factories.emplace_back(Position(START_X_FACTORY_POINT, START_Y_FACTORY_POINT),
        FACTORIES_INTERVAL);
    for(const auto& cell : this->factories.back().getOccupiedCells()){
        if(this->field.isInside(cell)){
            this->field.setPassability(cell, false);
        }
    }
 
    const int centerX = this->field.getWidth() / 2;
    const int centerY = this->field.getHeight() / 2;
    for(int offset = -1; offset <= 1; offset++){
        this->field.setPassability(Position(centerX + offset, centerY), false);
        this->field.setPassability(Position(centerX, centerY + offset), false);
    }
 
    const std::vector<Position> costTwoCells = {Position(centerX - 2, centerY - 2),
        Position(centerX + 2, centerY - 2), Position(centerX - 2, centerY + 2), Position(centerX + 2, centerY + 2)};
    for(const auto& pos : costTwoCells){
        if(this->field.isInside(pos) && this->field.isPassable(pos)){
            this->field.setCellMoveCost(pos, DOUBLE_MOVE_COST);
        }
    }
 
    const std::vector<Position> costThreeCells = {Position(1, 1), Position(lastX - 1, lastY - 1),
        Position(1, lastY - 1), Position(lastX - 1, 1)};
    for(const auto& pos : costThreeCells){
        if(this->field.isInside(pos) && this->field.isPassable(pos)){
            this->field.setCellMoveCost(pos, TRIPLE_MOVE_COST);
        }
    }
 
    this->playerId = this->addRobot(Robot("Player", PLAYER_INITIAL_HEALTH, PLAYER_INITIAL_ENERGY,
        PLAYER_INITIAL_ATTACK, PLAYER_EXP_TO_UP, true, false),
        Position(START_X_PLAYER_POINT, START_Y_PLAYER_POINT));
    this->chooseStartingAbility();
 
    this->addRobot(Robot("Friendly", FRIENDLY_INITIAL_HEALTH, FRIENDLY_INITIAL_ENERGY,
        FRIENDLY_INITIAL_ATTACK, FRIENDLY_EXP_TO_UP, false, true),
        Position(START_X_FRIENDLY_POINT, START_Y_FRIENDLY_POINT));
 
    const std::vector<Position> enemyPos = {Position(lastX, lastY), Position(lastX, 0), Position(0, lastY)};
    for(const auto& pos : enemyPos){
        this->addRobot(this->createEnemy("Enemy"), pos);
    }

    this->generateCellStatuses();
}
bool Battle::playerTurn(){
    while(this->robots[this->playerId].consumeRankUp()){
        this->chooseRankUpReward();
    }

    bool result = true;
    bool flag = true;
    while(flag){
        Robot& player = this->robots[this->playerId];
        if(!player.ifAlive()){
            flag = false;
            continue;
        }

        this->render();
        this->message.clear();

        if(player.getMovementPoints() <= 0){
            this->message = "No movement points left, turn ends";
            flag = false;
            continue;
        }

        this->renderer.showTurnPhrase(player);
        char input = 0;
        if(!(std::cin >> input)){
            result = false;
            flag = false;
            continue;
        }

        bool turnEnded = false;

        switch(input){
        case 'w':
            turnEnded = this->tryMovePlayer(0, -1);
            break;
        case 'a':
            turnEnded = this->tryMovePlayer(-1, 0);
            break;
        case 's':
            turnEnded = this->tryMovePlayer(0, 1);
            break;
        case 'd':
            turnEnded = this->tryMovePlayer(1, 0);
            break;
        case 'e':
            this->playerUseAbility();
            break;
        case 'v':
            this->renderer.switchMode();
            break;
        case 'q':
            flag = false;
            break;
        default:
            this->message = "Unknown command, try again";
            break;
        }

        if(!flag){
            continue;
        }

        if(this->isLevelComplete()){
            flag = false;
            continue;
        }

        while(this->robots[this->playerId].consumeRankUp()){
            this->chooseRankUpReward();
        }

        if(turnEnded){
            flag = false;
        }
    }
    return result;
}
void Battle::enemyTurn(){
    for(std::size_t id = 0; id < this->robots.size(); id++){
        if(!this->robots[this->playerId].ifAlive()){
            break;
        }
        const Robot& robot = this->robots[id];
        if(robot.ifPlayer() || robot.ifFriendly() || !robot.ifAlive()){
            continue;
        }
        this->takeEnemyTurn(static_cast<int>(id));
    }
}
void Battle::endTurn(){
    for(auto& robot : this->robots){
        if(robot.ifAlive()){
            robot.restoreEnergy(ENERGY_RESTORE_PER_TURN);
            robot.restoreMovementPoints();

            robot.processStatusesAtTurnEnd();
        }
    }

    this->removeDeadFromField();
}

void Battle::processFactories(){
    for(const auto& factory : this->factories){
        if(!factory.shouldSpawn(this->turnCounter)){
            continue;
        }

        for(const auto& candidate : factory.getSpawnCandidates()){
            if(!this->field.isFree(candidate)){
                continue;
            }
            this->addRobot(this->createEnemy("Spawned Enemy"), candidate);
            break;
        }
    }
}

void Battle::generateCellStatuses(){
    for(int y = 0; y < this->field.getHeight(); y++){
        for(int x = 0; x < this->field.getWidth(); x++){
            const Position position(x, y);
            if(!this->field.isPassable(position)){
                continue;
            }
 
            const int roll = std::rand() % PERCENT;
            int statusCount = 0;
            if(roll >= NO_STATUS_CELL_CHANCE + ONE_STATUS_CELL_CHANCE){
                statusCount = TWO_STATUSES;
            }else if(roll >= NO_STATUS_CELL_CHANCE){
                statusCount = ONE_STATUS;
            }
            for(int i = 0; i < statusCount; i++){
                this->field.addCellStatus(position, this->statusFactory.createRandom());
            }
        }
    }
}

Robot Battle::createEnemy(const std::string& name) const{
    Robot enemy(name, ENEMY_INITIAL_HEALTH, ENEMY_INITIAL_ENERGY, ENEMY_INITIAL_ATTACK,
        ENEMY_EXP_TO_UP, false, false);
    enemy.addAbility(this->abilityFactory.createEnemyAbility());
    return enemy;
}
void Battle::addMessage(const std::string& text){
    if(!this->message.empty()){
        this->message += "; ";
    }
    this->message += text;
}

int Battle::readChoice(int optionCount){
    int result = 0;
    bool flag = true;
    while(flag){
        this->renderer.showChoicePhrase(optionCount);
        int choice = 0;
        if(std::cin >> choice){
            if(choice >= 1 && choice <= optionCount){
                result = choice - 1;
                flag = false;
            }else{
                this->renderer.showWrongChoice();
            }
        }else if(std::cin.eof()){
            result = 0;
            flag = false;
        }else{
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            this->renderer.showNotANumber();
        }
    }
    return result;
}
void Battle::chooseStartingAbility(){
    std::vector<std::unique_ptr<Ability>> abilities = this->abilityFactory.createAll();
 
    std::vector<std::string> options;
    for(const auto& ability : abilities){
        options.push_back(ability->getDescription());
    }
    this->renderer.showMenu("Choose your starting ability:", options);

    const int choice = this->readChoice(static_cast<int>(abilities.size()));
    this->robots[this->playerId].addAbility(std::move(abilities[choice]));
}
void Battle::chooseRankUpReward(){
    Robot& player = this->robots[this->playerId];
 
    std::vector<std::unique_ptr<Ability>> learnableAbilities;
    for(auto& ability : this->abilityFactory.createAll()){
        if(!player.hasAbility(ability->getName())){
            learnableAbilities.push_back(std::move(ability));
        }
    }
    const int learnableCount = static_cast<int>(learnableAbilities.size());
 
    std::vector<std::string> options;
    for(const auto& ability : learnableAbilities){
        options.push_back("Learn " + ability->getDescription());
    }
    for(int index = 0; index < player.getAbilityCount(); index++){
        Ability& ability = player.getAbility(index);
        options.push_back("Upgrade " + ability.getName() + ": " + ability.getUpgradeDescription());
    }
    this->renderer.showMenu("Rank up! Choose a reward:", options);
 
    const int choice = this->readChoice(learnableCount + player.getAbilityCount());
    if(choice < learnableCount){
        this->addMessage("Learned " + learnableAbilities[choice]->getName());
        player.addAbility(std::move(learnableAbilities[choice]));
    }else{
        Ability& ability = player.getAbility(choice - learnableCount);
        ability.upgrade();
        this->addMessage("Upgraded " + ability.getName());
    }
}
void Battle::playerUseAbility(){
    Robot& player = this->robots[this->playerId];
 
    std::vector<std::string> options;
    for(int index = 0; index < player.getAbilityCount(); index++){
        options.push_back(player.getAbility(index).getDescription());
    }
    this->renderer.showMenu("Choose an ability:", options);
    const int index = this->readChoice(player.getAbilityCount());
    Ability& ability = player.getAbility(index);
 
    Position target = this->field.getRobotPosition(this->playerId);
    if(ability.needsTarget()){
        this->renderer.showTargetPhrase();
        int offsetX = 0;
        int offsetY = 0;
        if(!(std::cin >> offsetX >> offsetY)){
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            this->addMessage("Wrong target format");
            return;
        }
        target = Position(target.getX() + offsetX, target.getY() + offsetY);
    }
 
    if(this->useAbility(this->playerId, index, target)){
        this->addMessage(player.getName() + " uses " + ability.getName());
    }
}
bool Battle::useAbility(int userId, int abilityIndex, const Position& target){
    Robot& user = this->robots[userId];
    Ability& ability = user.getAbility(abilityIndex);
 
    if(user.getEnergy() < ability.getEnergyCost()){
        this->addMessage("Not enough energy");
        return false;
    }
    if(!user.tryStartAbilityUse()){
        this->addMessage(user.getName() + " is overloaded, ability is not activated");
        return false;
    }
    if(!ability.use(userId, target, this->field, this->robots)){
        this->addMessage("Wrong target for " + ability.getName());
        return false;
    }
 
    user.setEnergy(user.getEnergy() - ability.getEnergyCost());
    this->removeDeadFromField();
    return true;
}
void Battle::useEnemyAbility(int enemyId){
    Robot& enemy = this->robots[enemyId];
    Ability& ability = enemy.getAbility(0);
 
    while(enemy.getEnergy() >= ability.getEnergyCost()){
        const Position current = this->field.getRobotPosition(enemyId);
        Position target = current;
        if(ability.needsTarget()){
            target = this->findCellClosestToPlayer(current, ability.getRange());
            if(target == current){
                return;
            }
        }else if(enemy.getHealth() == enemy.getMaxHealth()){
            return;
        }
        if(!this->useAbility(enemyId, 0, target)){
            return;
        }
    }
}
Position Battle::findCellClosestToPlayer(const Position& origin, int range) const{
    const Position playerPos = this->field.getRobotPosition(this->playerId);
    Position closest = origin;
    for(int dy = -range; dy <= range; dy++){
        for(int dx = -range; dx <= range; dx++){
            const Position candidate(origin.getX() + dx, origin.getY() + dy);
            if(this->field.isFree(candidate)
                && candidate.distanceTo(playerPos) < closest.distanceTo(playerPos)){
                closest = candidate;
            }
        }
    }
    return closest;
}

void Battle::run(){
    this->setupLevel();
    this->renderer.begin();
 
    bool inputClosed = false;
    while(!this->isLevelComplete()){
        ++this->turnCounter;
        if(!this->playerTurn()){
            inputClosed = true;
            break;
        }
        if(this->isLevelComplete()){
            break;
        }
        this->enemyTurn();
        this->endTurn();
        this->processFactories();
    }
 
    this->render();
    if(inputClosed){
        this->renderer.showResult(ConsoleRenderer::Result::INPUT_CLOSED);
    }else if(this->robots[this->playerId].ifAlive()){
        this->renderer.showResult(ConsoleRenderer::Result::WIN);
    }else{
        this->renderer.showResult(ConsoleRenderer::Result::LOSE);
    }
}