#ifndef CHOICE_MENU_HPP
#define CHOICE_MENU_HPP

#include <string>
#include <vector>

#include "console_input.hpp"
#include "console_renderer.hpp"

class ChoiceMenu{
private:
    ConsoleRenderer& renderer;
    ConsoleInput& input;

public:
    ChoiceMenu(ConsoleRenderer& renderer, ConsoleInput& input);

    int choose(const std::string& title, const std::vector<std::string>& options) const;
};

#endif