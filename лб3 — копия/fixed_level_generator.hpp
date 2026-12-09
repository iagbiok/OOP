#ifndef FIXED_LEVEL_GENERATOR_HPP
#define FIXED_LEVEL_GENERATOR_HPP

#include <istream>
#include <string>
#include <vector>

#include "battle.hpp"
#include "field.hpp"
#include "game_rules.hpp"
#include "position.hpp"
#include "robot.hpp"

class FixedLevelGenerator{
private:
    std::vector<std::string> levelTexts;

    char getSymbol(const std::vector<std::string>& rows, int x, int y) const;
    std::vector<std::string> readRows(std::istream& in, int width, int height) const;
    Field createField(const std::vector<std::string>& rows) const;
    void readCellStatuses(std::istream& in, Field& field) const;
    Position findPlayerPosition(const std::vector<std::string>& rows) const;
    void placeRobots(Battle& battle, const std::vector<std::string>& rows) const;
    void placeFactories(Battle& battle, const std::vector<std::string>& rows) const;

public:
    explicit FixedLevelGenerator(const std::string& filePath);

    bool hasLevel(int levelIndex) const;
    Battle generate(int levelIndex, Robot player, const GameRules& rules) const;
    std::string getName() const;
};

#endif