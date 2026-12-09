#ifndef PLAYER_CONTROLLER_HPP
#define PLAYER_CONTROLLER_HPP

#include "ability_factory.hpp"
#include "battle.hpp"
#include "choice_menu.hpp"
#include "console_input.hpp"
#include "console_renderer.hpp"
#include "robot.hpp"

class PlayerController{
private:
    ConsoleRenderer& renderer;
    ConsoleInput& input;
    ChoiceMenu choiceMenu;
    AbilityFactory abilityFactory;

public:
    PlayerController(ConsoleRenderer& renderer, ConsoleInput& input);

    void chooseStartingAbility(Robot& player) const;
    void resolveRankUps(Battle& battle) const;
    void useAbility(Battle& battle) const;
};

#endif