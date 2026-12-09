#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

#include "render_style.hpp"

namespace{
    const std::vector<std::string> MODE_NAMES = {
        "standard", "enemies", "impassable_cells", "status_cells"
    };
    const std::vector<std::string> ENTITY_NAMES = {
        "player", "friendly", "enemy", "factory", "status_cell", "passable_cell", "impassable_cell"
    };
    const std::vector<char> DEFAULT_SYMBOLS = {'P', 'D', 'E', '@', '_', '_', 'X'};
    const std::vector<std::string> COLOR_NAMES = {
        "default", "black", "red", "green", "yellow", "blue", "magenta", "cyan", "white"
    };

    const int FIRST_FOREGROUND_CODE = 29;
    const int DEFAULT_FOREGROUND_CODE = 39;
    const int FIRST_BACKGROUND_CODE = 39;
    const int DEFAULT_BACKGROUND_CODE = 49;
}

RenderStyle::RenderStyle() : symbols{}, colorCodes{} {
    for(int mode = 0; mode < MODE_COUNT; mode++){
        for(int entity = 0; entity < ENTITY_COUNT; entity++){
            this->symbols[mode][entity] = DEFAULT_SYMBOLS[entity];
        }
    }
    const int enemiesMode = static_cast<int>(RenderMode::ENEMIES);
    const int impassableMode = static_cast<int>(RenderMode::IMPASSABLE_CELLS);
    const int statusMode = static_cast<int>(RenderMode::STATUS_CELLS);
    this->colorCodes[enemiesMode][static_cast<int>(RenderEntity::ENEMY)] =
        this->buildColorCode("white", "red");
    this->colorCodes[impassableMode][static_cast<int>(RenderEntity::IMPASSABLE_CELL)] =
        this->buildColorCode("black", "yellow");
    this->colorCodes[statusMode][static_cast<int>(RenderEntity::STATUS_CELL)] =
        this->buildColorCode("white", "magenta");
}

std::string RenderStyle::buildColorCode(const std::string& foregroundName,
        const std::string& backgroundName) const{
    int foregroundIndex = -1;
    int backgroundIndex = -1;
    for(int index = 0; index < static_cast<int>(COLOR_NAMES.size()); index++){
        if(foregroundName == COLOR_NAMES[index]){
            foregroundIndex = index;
        }
        if(backgroundName == COLOR_NAMES[index]){
            backgroundIndex = index;
        }
    }
    if(foregroundIndex < 0 || backgroundIndex < 0){
        throw std::runtime_error("unknown color " + foregroundName + " or " + backgroundName);
    }
    if(foregroundIndex == 0 && backgroundIndex == 0){
        return "";
    }

    int foregroundCode = DEFAULT_FOREGROUND_CODE;
    if(foregroundIndex > 0){
        foregroundCode = FIRST_FOREGROUND_CODE + foregroundIndex;
    }
    int backgroundCode = DEFAULT_BACKGROUND_CODE;
    if(backgroundIndex > 0){
        backgroundCode = FIRST_BACKGROUND_CODE + backgroundIndex;
    }
    return "\x1b[" + std::to_string(foregroundCode) + ";" + std::to_string(backgroundCode) + "m";
}
int RenderStyle::findModeIndex(const std::string& name) const{
    for(int index = 0; index < MODE_COUNT; index++){
        if(name == MODE_NAMES[index]){
            return index;
        }
    }
    throw std::runtime_error("unknown display mode " + name);
}
int RenderStyle::findEntityIndex(const std::string& name) const{
    for(int index = 0; index < ENTITY_COUNT; index++){
        if(name == ENTITY_NAMES[index]){
            return index;
        }
    }
    throw std::runtime_error("unknown entity " + name);
}

void RenderStyle::loadFromFile(const std::string& filePath){
    std::ifstream file(filePath);
    if(!file){
        throw std::runtime_error("cannot open file " + filePath);
    }

    std::string line;
    while(std::getline(file, line)){
        std::istringstream lineStream(line);
        std::string modeName;
        if(!(lineStream >> modeName)){
            continue;
        }
        std::string entityName;
        std::string symbolText;
        std::string foregroundName;
        std::string backgroundName;
        if(!(lineStream >> entityName >> symbolText >> foregroundName >> backgroundName) ||
                symbolText.size() != 1){
            throw std::runtime_error("wrong line format: " + line);
        }

        const int mode = this->findModeIndex(modeName);
        const int entity = this->findEntityIndex(entityName);
        this->symbols[mode][entity] = symbolText[0];
        this->colorCodes[mode][entity] = this->buildColorCode(foregroundName, backgroundName);
    }
}

char RenderStyle::getSymbol(RenderMode mode, RenderEntity entity) const{
    return this->symbols[static_cast<int>(mode)][static_cast<int>(entity)];
}
const std::string& RenderStyle::getColorCode(RenderMode mode, RenderEntity entity) const{
    return this->colorCodes[static_cast<int>(mode)][static_cast<int>(entity)];
}