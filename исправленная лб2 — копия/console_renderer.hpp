#ifndef CONSOLE_RENDERER_HPP
#define CONSOLE_RENDERER_HPP

#include <vector>
#include <string>
#include <memory>

class Field;
class Robot;
class RobotFactory;

class ConsoleRenderer{
private:
    enum class Mode{
        STANDARD,
        ENEMIES,
        IMPASSABLE_CELLS,
        STATUS_CELLS
    };
    static const int MODE_COUNT = 4;

    Mode mode;

    std::string getModeName() const;

public:
    enum class Result{
        WIN,
        LOSE,
        INPUT_CLOSED
    };

    ConsoleRenderer();

    void begin() const;
    void render(const Field& field, const std::vector<Robot>& robots,
        const std::vector<RobotFactory>& factories, const std::string& message) const;

    void showTurnPhrase(const Robot& player) const;
    void showMenu(const std::string& title, const std::vector<std::string>& options) const;
    void showChoicePhrase(int optionCount) const;
    void showWrongChoice() const;
    void showNotANumber() const;
    void showTargetPhrase() const;
    void showResult(Result result) const;

    void switchMode();
};

#endif