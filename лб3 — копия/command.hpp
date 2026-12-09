#ifndef COMMAND_HPP
#define COMMAND_HPP

enum class Command{
    MOVE_UP,
    MOVE_DOWN,
    MOVE_LEFT,
    MOVE_RIGHT,
    USE_ABILITY,
    SWITCH_VIEW_MODE,
    SKIP_TURN,
    SAVE_GAME,
    LOAD_GAME,
    EXIT_TO_MENU,
    UNKNOWN
};

#endif