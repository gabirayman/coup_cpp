// gabi.rayman@gmail.com
#include "Judge.hpp"
#include "Game.hpp"
#include <stdexcept>
#include <iostream>

namespace coup {

    Judge::Judge(Game& game, const std::string& name) 
        : Player(name, "Judge", game) {}

    void Judge::blockBribe(Player& other) {
        if (game->getLastDoer() != &other) {
            throw std::runtime_error(other.getName() + " did not go last turn");
        }
        if (game->getLastAction() != "bribe") {
            throw std::runtime_error(other.getName() + "'s last action was not bribe");
        }
        if (game->getLastActionBlocked()) {
            throw std::runtime_error(other.getName() + "'s last action was already blocked!");
        }
        
        std::cout << name << " blocks " << other.getName() << "'s bribe\n";
        other.cancelBribe();
        game->setLastAction(game->getLastDoer(), game->getLastTarget(), "bribe", true);
    }
    

}
