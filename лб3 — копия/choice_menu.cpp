#include "choice_menu.hpp"

ChoiceMenu::ChoiceMenu(ConsoleRenderer& renderer, ConsoleInput& input) :
    renderer{renderer}, input{input} {}

int ChoiceMenu::choose(const std::string& title, const std::vector<std::string>& options) const{
    const int optionCount = static_cast<int>(options.size());
    this->renderer.showMenu(title, options);

    int result = 0;
    bool flag = true;
    while(flag){
        this->renderer.showChoicePhrase(optionCount);
        int choice = 0;
        if(!this->input.readNumber(choice)){
            this->renderer.showNotANumber();
        }else if(choice < 1 || choice > optionCount){
            this->renderer.showWrongChoice();
        }else{
            result = choice - 1;
            flag = false;
        }
    }
    return result;
}