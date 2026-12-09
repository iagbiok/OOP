#include <stdexcept>

#include "robot.hpp"

namespace{
    constexpr int HEAL_AMOUNT = 20;
    constexpr int RANK_UP_HEALTH_BONUS = 20;
    constexpr int RANK_UP_ATTACK_BONUS = 5;
    constexpr int RANK_UP_MAX_ENERGY_BONUS = 10;
    constexpr int RANK_UP_EXP_MULTIPLIER = 2;

    constexpr int STARTING_EXP_AMOUNT = 0;
    constexpr int STARTING_RANK_VALUE = 1;
    constexpr int STARTING_SPEED_VALUE = 5;
    constexpr int STARTING_MVMT_POINTS_VALUE = 5;

    constexpr int STARTING_PENDING_RANK_UPS = 0;
}

Robot::Robot(const std::string& name, int maxHealth, int maxEnergy, int attack, int expToUp, bool isPlayer, bool isFriendly)
    : health{maxHealth}, maxHealth{maxHealth}, attack{attack}, energy{maxEnergy}, maxEnergy{maxEnergy},
    currentExp(STARTING_EXP_AMOUNT), expToUp{expToUp}, rank{STARTING_RANK_VALUE}, isPlayer{isPlayer}, isFriendly{isFriendly},
    name{name}, speed{STARTING_SPEED_VALUE}, movementPoints{STARTING_MVMT_POINTS_VALUE},
    pendingRankUps{STARTING_PENDING_RANK_UPS}, abilities{}, statuses{} {
    if(maxHealth <= 0){
        throw std::invalid_argument("maxHealth must be positive");
    }
    if(attack <= 0){
        throw std::invalid_argument("attack must be positive");
    }
    if(maxEnergy <= 0){
        throw std::invalid_argument("maxEnergy must be positive");
    }
    if(expToUp <= 0){
        throw std::invalid_argument("experienceToLevelUp must be positive");
    }
}

bool Robot::isEnemyOf(const Robot& other) const{
    const bool thisTeam = this->isPlayer || this->isFriendly;
    const bool otherTeam = other.isPlayer || other.isFriendly;
    return thisTeam != otherTeam;
}
void Robot::levelingUp(){
    ++this->rank;
    this->maxHealth += RANK_UP_HEALTH_BONUS;
    this->health = this->maxHealth;
    this->attack += RANK_UP_ATTACK_BONUS;
    this->maxEnergy += RANK_UP_MAX_ENERGY_BONUS;
    this->energy = this->maxEnergy;
    this->expToUp = this->expToUp * RANK_UP_EXP_MULTIPLIER;

    ++this->pendingRankUps;
}

void Robot::removeExpiredStatuses(){
    for(auto it = statuses.begin(); it != statuses.end();){
        if((*it)->isExpired()){
            it = statuses.erase(it);
        }else{
            ++it;
        }
    }
}

const std::string& Robot::getName() const{
    return this->name;
}
int Robot::getHealth() const{
    return this->health;
}
int Robot::getMaxHealth() const{
    return this->maxHealth;
}
int Robot::getAttack() const{
    return this->attack;
}
int Robot::getEnergy() const{
    return this->energy;
}
int Robot::getMaxEnergy() const{
    return this->maxEnergy;
}
int Robot::getCurrentExp() const{
    return this->currentExp;
}
int Robot::getExpToUp() const{
    return this->expToUp;
}
int Robot::getRank() const{
    return this->rank;
}

bool Robot::ifPlayer() const{
    return this->isPlayer;
}
bool Robot::ifFriendly() const{
    return this->isFriendly;
}
bool Robot::ifAlive() const{
    return (this->getHealth() > 0);
}

void Robot::setHealth(int health){
    if(health < 0){
        health = 0;
    }else if(health > this->maxHealth){
        health = this->maxHealth;
    }
    this->health = health;
}
void Robot::setAttack(int attack){
    if(attack <= 0){
        throw std::invalid_argument("Attack must be positive");
    }
    this->attack = attack;
}
void Robot::setEnergy(int energy){
    if(energy < 0){
        energy = 0;
    }else if(energy > this->maxEnergy){
        energy = this->maxEnergy;
    }
    this->energy = energy;
}
void Robot::addExp(int exp){
    if(exp <= 0){
        return;
    }
    this->currentExp += exp;
    while(this->currentExp >= this->expToUp){
        this->currentExp -= this->expToUp;
        this->levelingUp();
    }
}

void Robot::heal(int healing){
    if(healing > 0){
        this->setHealth(this->health + healing);
    }
}
void Robot::takeDamage(int damage){
    if(damage > 0){
        for(auto& status : this->statuses){
            damage = status->absorbDamage(damage);
        }
        this->setHealth(this->health - damage);
    }
}
void Robot::interact(Robot& other){
    if(this->isEnemyOf(other)){
        this->takeDamage(other.attack);
        other.takeDamage(this->attack);

        if(!other.ifAlive() && this->ifAlive()){
            this->addExp(other.getExpToUp());
        }
        if(!(this->ifAlive()) && other.ifAlive()){
            other.addExp(getExpToUp());
        }
    }else{
        this->heal(HEAL_AMOUNT);
        other.heal(HEAL_AMOUNT);
    }
}
void Robot::restoreEnergy(int energy){
    if(energy <= 0){
        return;
    }
    setEnergy(this->energy + energy);
}

int Robot::getSpeed() const{
    return this->speed;
}
void Robot::setSpeed(int speed){
    if(speed > 0){
        this->speed = speed;
        this->movementPoints = speed;
    }
}
int Robot::getMovementPoints() const{
    return this->movementPoints;
}
void Robot::restoreMovementPoints(){
    this->movementPoints = this->speed;
}
bool Robot::spendMovementPoints(int movementPoints){
    if(movementPoints < 0 || movementPoints > this->movementPoints){
        return false;
    }
    this->movementPoints -= movementPoints;
    return true;
}

void Robot::dealDamage(Robot& target, int damage){
    const bool targetWasAlive = target.ifAlive();
    target.takeDamage(damage);
    if(targetWasAlive && !target.ifAlive()){
        this->addExp(target.getExpToUp());
    }
}

bool Robot::consumeRankUp(){
    if(this->pendingRankUps <= 0){
        return false;
    }
    --this->pendingRankUps;
    return true;
}

void Robot::addAbility(std::unique_ptr<Ability> ability){
    this->abilities.push_back(std::move(ability));
}
bool Robot::hasAbility(const std::string& name) const{
    for(const auto& ability : this->abilities){
        if(ability->getName() == name){
            return true;
        }
    }
    return false;
}
int Robot::getAbilityCount() const{
    return static_cast<int>(this->abilities.size());
}
Ability& Robot::getAbility(int index){
    if(index < 0 || index >= this->getAbilityCount()){
        throw std::out_of_range("Ability index is out of range");
    }
    return *this->abilities[index];
}
std::vector<std::string> Robot::getAbilityNames() const{
    std::vector<std::string> names;
    for(const auto& ability : this->abilities){
        names.push_back(ability->getName());
    }
    return names;
}

void Robot::addStatus(std::unique_ptr<Status> status){
    this->removeExpiredStatuses();
    for(auto& existing : this->statuses){
        if(existing->getName() == status->getName()){
            existing->merge(*status);
            return;
        }
    }
    this->statuses.push_back(std::move(status));
}
bool Robot::canMove() const{
    for(const auto& status : this->statuses){
        if(status->blocksMovement()){
            return false;
        }
    }
    return true;
}
bool Robot::tryStartAbilityUse(){
    bool allowed = true;
    for(auto& status : this->statuses){
        if(status->blocksAbilities()){
            allowed = false;
            status->onAbilityAttempt();
        }
    }
    this->removeExpiredStatuses();
    return allowed;
}
void Robot::processStatusesAtTurnEnd(){
    for(std::size_t index = 0; index < this->statuses.size(); index++){
        this->statuses[index]->onTurnEnd(*this);
    }
    this->removeExpiredStatuses();
}
std::vector<std::string> Robot::getStatusNames() const{
    std::vector<std::string> names;
    for(const auto& status : this->statuses){
        if(!status->isExpired()){
            names.push_back(status->getName());
        }
    }
    return names;
}