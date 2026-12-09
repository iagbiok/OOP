#ifndef RENDER_STYLE_HPP
#define RENDER_STYLE_HPP

#include <string>

#include "render_entity.hpp"
#include "render_mode.hpp"

class RenderStyle{
private:
    static const int MODE_COUNT = 4;
    static const int ENTITY_COUNT = 7;

    char symbols[MODE_COUNT][ENTITY_COUNT];
    std::string colorCodes[MODE_COUNT][ENTITY_COUNT];

    std::string buildColorCode(const std::string& foregroundName,
        const std::string& backgroundName) const;
    int findModeIndex(const std::string& name) const;
    int findEntityIndex(const std::string& name) const;

public:
    RenderStyle();

    void loadFromFile(const std::string& filePath);
    char getSymbol(RenderMode mode, RenderEntity entity) const;
    const std::string& getColorCode(RenderMode mode, RenderEntity entity) const;
};

#endif