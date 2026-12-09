#ifndef GAME_RULES_HPP
#define GAME_RULES_HPP

#include <istream>
#include <ostream>
#include <string>
#include <vector>

#include "modifier.hpp"

class GameRules{
private:
    int enemyRankBonus;
    std::vector<Modifier> modifiers;

public:
    GameRules();
    GameRules(int enemyRankBonus, const std::vector<Modifier>& modifiers);
    explicit GameRules(std::istream& in);

    void save(std::ostream& out) const;

    int getEnemyRankBonus() const;
    bool hasModifier(Modifier modifier) const;
    std::string describe() const;
};

#endif