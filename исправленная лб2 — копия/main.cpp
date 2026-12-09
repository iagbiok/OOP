#include <iostream>
#include <exception>

#include "battle.hpp"

int main(){
    try{
        std::cout << "Game starts! Enter two numbers - width and height of a field (min size - 6x6, max size - 20x20).\n";

        int width = 0;
        int height = 0;
        std::cin >> width >> height;
        if(!std::cin){
            std::cerr << "Invalid input: expected two integers\n";
            return 1;
        }

        Battle battle(width, height);
        battle.run();
    }catch(const std::exception& error){
        std::cerr << "Fatal error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}