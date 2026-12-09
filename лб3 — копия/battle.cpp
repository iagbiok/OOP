#include <cstdlib>
#include <istream>
#include <ostream>
#include <stdexcept>
#include <utility>

#include "battle.hpp"

namespace{
    const int ENERGY_RESTORE_PER_TURN = 5;
    const int START_TURN = 1;
    const int FACTORIES_INTERVAL = 3;
    const int FIRST_ENEMY_RANK = 1;
}

Battle::Battle(Field field, Robot player, const Position& playerPosition,
    int enemyRank, const GameRules& rules) : field{std::move(field)}, robots{}, factories{},
        turnCounter{START_TURN}, enemyRank{enemyRank + rules.getEnemyRankBonus()}, message{},
        rules{rules}, abilityUsedThisTurn{false}, robotCreator{},
        abilityFactory{}, statusFactory{} {
    if(enemyRank < FIRST_ENEMY_RANK){
        throw std::invalid_argument("enemyRank must be positive");
    }
    this->addRobot(std::move(player), playerPosition);
}
Battle::Battle(std::istream& in) : field{in}, robots{}, factories{}, turnCounter{START_TURN},
        enemyRank{FIRST_ENEMY_RANK}, message{}, rules{}, abilityUsedThisTurn{false},
        robotCreator{}, abilityFactory{}, statusFactory{} {
    int robotCount = 0;
    in >> this->enemyRank >> this->turnCounter >> robotCount;
    if(!in || this->enemyRank < FIRST_ENEMY_RANK || this->turnCounter < START_TURN ||
            robotCount <= 0){
        throw std::invalid_argument("Invalid battle data");
    }
    for(int index = 0; index < robotCount; index++){
        this->robots.emplace_back(in);
    }

    int factoryCount = 0;
    if(!(in >> factoryCount) || factoryCount < 0){
        throw std::invalid_argument("Invalid factories data");
    }
    for(int index = 0; index < factoryCount; index++){
        this->factories.emplace_back(in);
    }

    int savedAbilityUsed = 0;
    if(!(in >> savedAbilityUsed) || (savedAbilityUsed != 0 && savedAbilityUsed != 1)){
        throw std::invalid_argument("Invalid ability usage data");
    }
    this->abilityUsedThisTurn = (savedAbilityUsed != 0);
    this->rules = GameRules(in);
    this->validateLoadedState();
}

void Battle::save(std::ostream& out) const{
    this->field.save(out);
    out << this->enemyRank << ' ' << this->turnCounter << ' ' << this->robots.size() << '\n';
    for(auto& robot : this->robots){
        robot.save(out);
    }
    out << this->factories.size() << '\n';
    for(auto& factory : this->factories){
        factory.save(out);
    }
    if(this->abilityUsedThisTurn){
        out << 1 << '\n';
    }else{
        out << 0 << '\n';
    }
    this->rules.save(out);
}

int Battle::addRobot(Robot robot, const Position& position){
    this->robots.push_back(std::move(robot));
    const int id = static_cast<int>(this->robots.size()) - 1;
    this->field.placeRobot(id, position);
    return id;
}
void Battle::spawnEnemy(const std::string& name, const Position& position){
    this->addRobot(this->robotCreator.createEnemy(name, this->enemyRank), position);
}
void Battle::validateLoadedState() const{
    if(!this->robots[PLAYER_ID].ifPlayer()){
        throw std::invalid_argument("The first robot must be the player");
    }

    std::vector<int> timesOnField(this->robots.size(), 0);
    for(int y = 0; y < this->field.getHeight(); y++){
        for(int x = 0; x < this->field.getWidth(); x++){
            const int robotId = this->field.getRobotIdAt(Position(x, y));
            if(robotId == Field::NO_ROBOT){
                continue;
            }
            if(robotId >= static_cast<int>(this->robots.size()) || timesOnField[robotId] > 0){
                throw std::invalid_argument("Wrong robot placement on the field");
            }
            timesOnField[robotId] = 1;
        }
    }
    for(std::size_t id = 0; id < this->robots.size(); id++){
        if(this->robots[id].ifAlive() != (timesOnField[id] == 1)){
            throw std::invalid_argument("Robots do not match the field");
        }
        if(id != PLAYER_ID && this->robots[id].ifPlayer()){
            throw std::invalid_argument("There must be only one player");
        }
    }

    for(auto& factory : this->factories){
        for(auto& cell : factory.getOccupiedCells()){
            if(!this->field.isInside(cell)){
                throw std::invalid_argument("Robot factory is outside the field");
            }
        }
    }
}

void Battle::addFriendly(const Position& position){
    this->addRobot(this->robotCreator.createFriendly(), position);
}
void Battle::addEnemy(const Position& position){
    this->spawnEnemy("Enemy", position);
}
void Battle::addFactory(const Position& topLeft){
    this->factories.emplace_back(topLeft, FACTORIES_INTERVAL);
    for(auto& cell : this->factories.back().getOccupiedCells()){
        if(this->field.isInside(cell)){
            this->field.setPassability(cell, false);
        }
    }
}

const Field& Battle::getField() const{
    return this->field;
}
const std::vector<Robot>& Battle::getRobots() const{
    return this->robots;
}
const std::vector<RobotFactory>& Battle::getFactories() const{
    return this->factories;
}
const Robot& Battle::getPlayer() const{
    return this->robots[PLAYER_ID];
}
const std::string& Battle::getMessage() const{
    return this->message;
}
const GameRules& Battle::getRules() const{
    return this->rules;
}
void Battle::addMessage(const std::string& text){
    if(!this->message.empty()){
        this->message += "; ";
    }
    this->message += text;
}
void Battle::clearMessage(){
    this->message.clear();
}

void Battle::removeDeadFromField(){
    for(std::size_t id = 0; id < this->robots.size(); id++){
        if(!this->robots[id].ifAlive()){
            this->field.removeRobot(static_cast<int>(id));
        }
    }
}

bool Battle::isPlayerAlive() const{
    return this->robots[PLAYER_ID].ifAlive();
}
bool Battle::isComplete() const{
    if(!this->isPlayerAlive()){
        return true;
    }
    for(auto& robot : this->robots){
        if(!robot.ifPlayer() && !robot.ifFriendly() && robot.ifAlive()){
            return false;
        }
    }
    return true;
}
Robot Battle::releasePlayer(){
    return std::move(this->robots[PLAYER_ID]);
}

void Battle::takeEnemyTurn(int enemyId){
    Robot& enemy = this->robots[enemyId];
    Robot& player = this->robots[PLAYER_ID];

    this->useEnemyAbility(enemyId);

    if(!enemy.canMove()){
        return;
    }
 
    const Position enemyPos = this->field.getRobotPosition(enemyId);
    const Position playerPos = this->field.getRobotPosition(PLAYER_ID);
 
    const int dx = playerPos.getX() - enemyPos.getX();
    const int dy = playerPos.getY() - enemyPos.getY();
    if(std::abs(dx) + std::abs(dy) == 1){
        enemy.interact(player);
        this->addMessage(enemy.getName() + " attacks " + player.getName());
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
bool Battle::movePlayer(int dx, int dy){
    Robot& player = this->robots[PLAYER_ID];
    if(!player.ifAlive()){
        return true;
    }

    if(!player.canMove()){
        this->message = "You are slowed and cannot move!";
        return false;
    }

    const Position current = this->field.getRobotPosition(PLAYER_ID);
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
 
    this->field.moveRobot(PLAYER_ID, target, player);
    return false;
}

void Battle::enemyTurn(){
    for(std::size_t id = 0; id < this->robots.size(); id++){
        if(!this->isPlayerAlive()){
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
    for(auto& factory : this->factories){
        if(!factory.shouldSpawn(this->turnCounter)){
            continue;
        }

        for(auto& candidate : factory.getSpawnCandidates()){
            if(!this->field.isFree(candidate)){
                continue;
            }
            this->spawnEnemy("Spawned Enemy", candidate);
            break;
        }
    }
}
void Battle::finishPlayerTurn(){
    this->enemyTurn();
    this->endTurn();
    if(this->rules.hasModifier(Modifier::RANDOM_STATUS_EACH_TURN) && this->isPlayerAlive()){
        std::unique_ptr<Status> status = this->statusFactory.createRandom();
        this->addMessage(this->robots[PLAYER_ID].getName() + " gets status " + status->getName());
        this->robots[PLAYER_ID].addStatus(std::move(status));
    }
    this->processFactories();
    ++this->turnCounter;
    this->abilityUsedThisTurn = false;
}

std::vector<std::string> Battle::getPlayerAbilityDescriptions() const{
    const Robot& player = this->robots[PLAYER_ID];
    std::vector<std::string> descriptions;
    for(int index = 0; index < player.getAbilityCount(); index++){
        descriptions.push_back(player.getAbility(index).getDescription());
    }
    return descriptions;
}
bool Battle::doesPlayerAbilityNeedTarget(int abilityIndex) const{
    return this->robots[PLAYER_ID].getAbility(abilityIndex).needsTarget();
}
void Battle::usePlayerAbility(int abilityIndex, const Position& targetOffset){
    if(this->rules.hasModifier(Modifier::SINGLE_ABILITY_USE) && this->abilityUsedThisTurn){
        this->addMessage("Only one ability use per turn is allowed");
        return;
    }
    Robot& player = this->robots[PLAYER_ID];
    const Position playerPosition = this->field.getRobotPosition(PLAYER_ID);
    const Position target(playerPosition.getX() + targetOffset.getX(),
        playerPosition.getY() + targetOffset.getY());

    if(this->useAbility(PLAYER_ID, abilityIndex, target)){
        this->abilityUsedThisTurn = true;
        this->addMessage(player.getName() + " uses " + player.getAbility(abilityIndex).getName());
    }
}

std::vector<std::unique_ptr<Ability>> Battle::getLearnableAbilities() const{
    const Robot& player = this->robots[PLAYER_ID];
    std::vector<std::unique_ptr<Ability>> learnableAbilities;
    std::vector<std::unique_ptr<Ability>> allAbilities = this->abilityFactory.createAll();
    for(auto& ability : allAbilities){
        if(!player.hasAbility(ability->getName())){
            learnableAbilities.push_back(std::move(ability));
        }
    }
    return learnableAbilities;
}
bool Battle::consumePlayerRankUp(){
    return this->isPlayerAlive() && this->robots[PLAYER_ID].consumeRankUp();
}
std::vector<std::string> Battle::getRankUpOptions() const{
    const Robot& player = this->robots[PLAYER_ID];

    std::vector<std::string> options;
    std::vector<std::unique_ptr<Ability>> learnableAbilities = this->getLearnableAbilities();
    for(auto& ability : learnableAbilities){
        options.push_back("Learn " + ability->getDescription());
    }
    if(this->rules.hasModifier(Modifier::NO_ABILITY_UPGRADES)){
        return options;
    }
    for(int index = 0; index < player.getAbilityCount(); index++){
        const Ability& ability = player.getAbility(index);
        options.push_back("Upgrade " + ability.getName() + ": " + ability.getUpgradeDescription());
    }
    return options;
}
void Battle::applyRankUpChoice(int choice){
    Robot& player = this->robots[PLAYER_ID];
    std::vector<std::unique_ptr<Ability>> learnableAbilities = this->getLearnableAbilities();
    const int learnableCount = static_cast<int>(learnableAbilities.size());

    if(choice < learnableCount){
        this->addMessage("Learned " + learnableAbilities[choice]->getName());
        player.addAbility(std::move(learnableAbilities[choice]));
    }else{
        Ability& ability = player.getAbility(choice - learnableCount);
        ability.upgrade();
        this->addMessage("Upgraded " + ability.getName());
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
        if(!this->useAbility(enemyId, 0, target) ||
                this->rules.hasModifier(Modifier::SINGLE_ABILITY_USE)){
            return;
        }
    }
}
Position Battle::findCellClosestToPlayer(const Position& origin, int range) const{
    const Position playerPos = this->field.getRobotPosition(PLAYER_ID);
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