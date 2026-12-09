#ifndef ROBOT_HPP
#define ROBOT_HPP

#include <istream>
#include <ostream>
#include <string>
#include <memory>
#include <vector>
 
#include "ability.hpp"
#include "status.hpp"

class Robot{
private:
    int health;
    int maxHealth;
    int attack;
    int energy;
    int maxEnergy;
    int currentExp;
    int expToUp;
    int rank;
    bool isPlayer;
    bool isFriendly;
    std::string name;

    int speed;
    int movementPoints;

    int pendingRankUps;

    std::vector<std::unique_ptr<Ability>> abilities;
    std::vector<std::unique_ptr<Status>> statuses;

    void validateCharacteristics() const;
    void checkAbilityIndex(int index) const;
    bool isEnemyOf(const Robot& other) const;
    void increaseCharacteristics();
    void levelingUp();
    
    void removeExpiredStatuses();

public:
    Robot(const std::string& name, int maxHealth, int maxEnergy, int attack,
        int expToUp, bool isPlayer, bool isFriendly);
    explicit Robot(std::istream& in);

    void save(std::ostream& out) const;

    const std::string& getName() const;
    int getHealth() const;
    int getMaxHealth() const;
    int getAttack() const;
    int getEnergy() const;
    int getMaxEnergy() const;
    int getCurrentExp() const;
    int getExpToUp() const;
    int getRank() const;

    bool ifPlayer() const;
    bool ifFriendly() const;
    bool ifAlive() const;

    void setHealth(int health);
    void setAttack(int attack);
    void setEnergy(int energy);
    void addExp(int exp);

    void heal(int healing);
    void takeDamage(int damage);
    void interact(Robot& other);
    void restoreEnergy(int energy);

    int getSpeed() const;
    void setSpeed(int speed);
    int getMovementPoints() const;
    void restoreMovementPoints();
    bool spendMovementPoints(int movementPoints);

    void dealDamage(Robot& target, int damage);

    bool consumeRankUp();
    void raiseRank(int rankCount);
    void prepareForNextLevel(bool keepStatuses);

    void addAbility(std::unique_ptr<Ability> ability);
    bool hasAbility(const std::string& name) const;
    int getAbilityCount() const;
    Ability& getAbility(int index);
    const Ability& getAbility(int index) const;
    std::vector<std::string> getAbilityNames() const;

    void addStatus(std::unique_ptr<Status> status);
    bool canMove() const;
    bool tryStartAbilityUse();
    void processStatusesAtTurnEnd();
    std::vector<std::string> getStatusNames() const;
};

#endif