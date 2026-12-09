#ifndef FILE_VISUALIZATION_HPP
#define FILE_VISUALIZATION_HPP

#include <string>

#include "render_style.hpp"

class FileVisualization{
private:
    std::string filePath;

public:
    explicit FileVisualization(const std::string& filePath) : filePath{filePath} {}

    RenderStyle createStyle() const{
        RenderStyle style;
        style.loadFromFile(this->filePath);
        return style;
    }
};

#endif