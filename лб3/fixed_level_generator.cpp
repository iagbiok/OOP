#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>

#include "fixed_level_generator.hpp"
#include "robot_creator.hpp"
#include "status_factory.hpp"

namespace{
    const std::string LEVEL_KEYWORD = "LEVEL";
    const std::string STATUS_KEYWORD = "STATUS";
    const std::string END_KEYWORD = "END";

    const char PASSABLE_SYMBOL = '_';
    const char IMPASSABLE_SYMBOL = 'X';
    const char PLAYER_SYMBOL = 'P';
    const char FRIENDLY_SYMBOL = 'D';
    const char ENEMY_SYMBOL = 'E';
    const char FACTORY_SYMBOL = '@';
    const char MIN_MOVE_COST_SYMBOL = '2';
    const char MAX_MOVE_COST_SYMBOL = '9';

    const int FACTORY_CELLS_COUNT = 4;
}

FixedLevelGenerator::FixedLevelGenerator(const std::string& filePath) : levelTexts{} {
    std::ifstream file(filePath);
    if(!file){
        throw std::runtime_error("cannot open file " + filePath);
    }

    std::string currentText;
    bool insideLevel = false;
    std::string line;
    while(std::getline(file, line)){
        std::istringstream lineStream(line);
        std::string firstWord;
        if(!(lineStream >> firstWord)){
            continue;
        }
        if(firstWord == LEVEL_KEYWORD){
            if(insideLevel){
                throw std::runtime_error("level has no " + END_KEYWORD);
            }
            insideLevel = true;
            currentText.clear();
        }else if(!insideLevel){
            throw std::runtime_error("unexpected line outside of a level: " + line);
        }

        currentText += line + '\n';
        if(firstWord == END_KEYWORD){
            this->levelTexts.push_back(currentText);
            insideLevel = false;
        }
    }
    if(insideLevel){
        throw std::runtime_error("level has no " + END_KEYWORD);
    }
    if(this->levelTexts.empty()){
        throw std::runtime_error("file has no levels");
    }

    const RobotCreator robotCreator;
    for(std::size_t index = 0; index < this->levelTexts.size(); index++){
        this->generate(static_cast<int>(index), robotCreator.createPlayer(), GameRules());
    }
}

char FixedLevelGenerator::getSymbol(const std::vector<std::string>& rows, int x, int y) const{
    if(y < 0 || y >= static_cast<int>(rows.size()) || x < 0 ||
            x >= static_cast<int>(rows[y].size())){
        return '\0';
    }
    return rows[y][x];
}
std::vector<std::string> FixedLevelGenerator::readRows(std::istream& in, int width,
        int height) const{
    std::vector<std::string> rows;
    for(int y = 0; y < height; y++){
        std::string row;
        if(!(in >> row) || static_cast<int>(row.size()) != width){
            throw std::runtime_error("wrong map row " + std::to_string(y + 1));
        }
        rows.push_back(row);
    }
    return rows;
}
Field FixedLevelGenerator::createField(const std::vector<std::string>& rows) const{
    Field field(static_cast<int>(rows[0].size()), static_cast<int>(rows.size()));
    for(int y = 0; y < field.getHeight(); y++){
        for(int x = 0; x < field.getWidth(); x++){
            const char symbol = rows[y][x];
            const Position position(x, y);
            if(symbol == IMPASSABLE_SYMBOL){
                field.setPassability(position, false);
            }else if(symbol >= MIN_MOVE_COST_SYMBOL && symbol <= MAX_MOVE_COST_SYMBOL){
                field.setCellMoveCost(position, symbol - '0');
            }else if(symbol != PASSABLE_SYMBOL && symbol != PLAYER_SYMBOL &&
                    symbol != FRIENDLY_SYMBOL && symbol != ENEMY_SYMBOL &&
                    symbol != FACTORY_SYMBOL){
                throw std::runtime_error(std::string("unknown map symbol ") + symbol);
            }
        }
    }
    return field;
}
void FixedLevelGenerator::readCellStatuses(std::istream& in, Field& field) const{
    const StatusFactory statusFactory;
    std::string keyword;
    while(in >> keyword && keyword != END_KEYWORD){
        int x = 0;
        int y = 0;
        std::string statusName;
        int strength = 0;
        if(keyword != STATUS_KEYWORD || !(in >> x >> y >> statusName >> strength)){
            throw std::runtime_error("wrong status line");
        }
        field.addCellStatus(Position(x, y), statusFactory.create(statusName, strength));
    }
}
Position FixedLevelGenerator::findPlayerPosition(const std::vector<std::string>& rows) const{
    bool found = false;
    Position playerPosition;
    for(int y = 0; y < static_cast<int>(rows.size()); y++){
        for(int x = 0; x < static_cast<int>(rows[y].size()); x++){
            if(rows[y][x] != PLAYER_SYMBOL){
                continue;
            }
            if(found){
                throw std::runtime_error("level has several player positions");
            }
            found = true;
            playerPosition = Position(x, y);
        }
    }
    if(!found){
        throw std::runtime_error("level has no player position");
    }
    return playerPosition;
}
void FixedLevelGenerator::placeRobots(Battle& battle, const std::vector<std::string>& rows) const{
    int enemyCount = 0;
    for(int y = 0; y < static_cast<int>(rows.size()); y++){
        for(int x = 0; x < static_cast<int>(rows[y].size()); x++){
            if(rows[y][x] == FRIENDLY_SYMBOL){
                battle.addFriendly(Position(x, y));
            }else if(rows[y][x] == ENEMY_SYMBOL){
                battle.addEnemy(Position(x, y));
                ++enemyCount;
            }
        }
    }
    if(enemyCount == 0){
        throw std::runtime_error("level has no enemies");
    }
}
void FixedLevelGenerator::placeFactories(Battle& battle,
        const std::vector<std::string>& rows) const{
    int factoryCellCount = 0;
    int factoryCount = 0;
    for(int y = 0; y < static_cast<int>(rows.size()); y++){
        for(int x = 0; x < static_cast<int>(rows[y].size()); x++){
            if(rows[y][x] != FACTORY_SYMBOL){
                continue;
            }
            ++factoryCellCount;
            if(this->getSymbol(rows, x - 1, y) == FACTORY_SYMBOL ||
                    this->getSymbol(rows, x, y - 1) == FACTORY_SYMBOL){
                continue;
            }
            if(this->getSymbol(rows, x + 1, y) != FACTORY_SYMBOL ||
                    this->getSymbol(rows, x, y + 1) != FACTORY_SYMBOL ||
                    this->getSymbol(rows, x + 1, y + 1) != FACTORY_SYMBOL){
                throw std::runtime_error("robot factory must occupy 2x2 cells");
            }
            battle.addFactory(Position(x, y));
            ++factoryCount;
        }
    }
    if(factoryCellCount != factoryCount * FACTORY_CELLS_COUNT){
        throw std::runtime_error("robot factory must occupy 2x2 cells");
    }
}

bool FixedLevelGenerator::hasLevel(int levelIndex) const{
    return levelIndex >= 0 && levelIndex < static_cast<int>(this->levelTexts.size());
}
Battle FixedLevelGenerator::generate(int levelIndex, Robot player, const GameRules& rules) const{
    if(!this->hasLevel(levelIndex)){
        throw std::out_of_range("Level index is out of range");
    }
    std::istringstream levelStream(this->levelTexts[levelIndex]);

    std::string keyword;
    int width = 0;
    int height = 0;
    int enemyRank = 0;
    levelStream >> keyword >> width >> height >> enemyRank;
    if(!levelStream || height <= 0 || width <= 0){
        throw std::runtime_error("wrong level header");
    }

    const std::vector<std::string> rows = this->readRows(levelStream, width, height);
    Field field = this->createField(rows);
    this->readCellStatuses(levelStream, field);

    Battle battle(std::move(field), std::move(player), this->findPlayerPosition(rows),
        enemyRank, rules);
    this->placeRobots(battle, rows);
    this->placeFactories(battle, rows);
    return battle;
}
std::string FixedLevelGenerator::getName() const{
    return "fixed";
}