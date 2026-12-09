#include <string>
#include <utility>
#include <vector>

#include "player_controller.hpp"

PlayerController::PlayerController(ConsoleRenderer& renderer, ConsoleInput& input)
    : renderer{renderer}, input{input}, choiceMenu{renderer, input}, abilityFactory{} {}

void PlayerController::chooseStartingAbility(Robot& player) const{
    std::vector<std::unique_ptr<Ability>> abilities = this->abilityFactory.createAll();

    std::vector<std::string> options;
    for(auto& ability : abilities){
        options.push_back(ability->getDescription());
    }
    const int choice = this->choiceMenu.choose("Choose your starting ability:", options);
    player.addAbility(std::move(abilities[choice]));
}
void PlayerController::resolveRankUps(Battle& battle) const{
    while(battle.consumePlayerRankUp()){
        const std::vector<std::string> options = battle.getRankUpOptions();
        if(!options.empty()){
            battle.applyRankUpChoice(this->choiceMenu.choose("Rank up! Choose a reward:", options));
        }
    }
}
void PlayerController::useAbility(Battle& battle) const{
    const int abilityIndex = this->choiceMenu.choose("Choose an ability:",
        battle.getPlayerAbilityDescriptions());

    Position targetOffset;
    if(battle.doesPlayerAbilityNeedTarget(abilityIndex)){
        this->renderer.showTargetPhrase();
        if(!this->input.readTargetOffset(targetOffset)){
            battle.addMessage("Wrong target format");
            return;
        }
    }
    battle.usePlayerAbility(abilityIndex, targetOffset);
}