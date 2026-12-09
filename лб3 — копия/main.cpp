#include <iostream>
#include <exception>

#include "game_launcher.hpp"

int main(){
    try{
        GameLauncher launcher;
        launcher.run();
    }catch(const std::exception& error){
        std::cerr << "Fatal error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}