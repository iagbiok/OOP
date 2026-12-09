#ifndef GAME_LAUNCHER_HPP
#define GAME_LAUNCHER_HPP

#include "console_input.hpp"
#include "console_renderer.hpp"
#include "key_bindings.hpp"

class GameLauncher{
private:
    ConsoleRenderer renderer;

    KeyBindings loadKeyBindings() const;
    template<typename LevelGenerator, typename Visualization>
    void playGame(ConsoleInput& input, LevelGenerator levelGenerator, Visualization visualization);
    template<typename Visualization>
    void playFixedLevels(ConsoleInput& input, Visualization visualization);
    template<typename Visualization>
    void chooseGameMode(ConsoleInput& input, Visualization visualization);

public:
    void run();
};

#endif