#ifndef CONSOLE_RENDERER_HPP
#define CONSOLE_RENDERER_HPP

#include <vector>
#include <string>
#include <memory>

#include "position.hpp"
#include "render_entity.hpp"
#include "render_mode.hpp"
#include "render_style.hpp"

class Field;
class Robot;
class RobotFactory;

class ConsoleRenderer{
private:
    static const int MODE_COUNT = 4;

    RenderMode mode;
    RenderStyle style;

    std::string getModeName() const;
    RenderEntity chooseEntity(const Field& field, const std::vector<Robot>& robots, const Position& position,
        bool isFactoryCell) const;

public:
    enum class Result{
        WIN,
        LOSE
    };

    ConsoleRenderer();

    void begin() const;
    void render(const Field& field, const std::vector<Robot>& robots,
        const std::vector<RobotFactory>& factories, const std::string& message, int levelNumber,
        const std::string& rulesDescription) const;

    void showTurnPhrase(const Robot& player, const std::string& controlsDescription) const;
    void showNotice(const std::string& text) const;
    void showMenu(const std::string& title, const std::vector<std::string>& options) const;
    void showChoicePhrase(int optionCount) const;
    void showWrongChoice() const;
    void showNotANumber() const;
    void showTargetPhrase() const;
    void showResult(Result result, int completedLevels) const;

    void switchMode();
    void setStyle(const RenderStyle& style);
};

#endif