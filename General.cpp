// gabi.rayman@gmail.com
#include "General.hpp"
#include "Game.hpp"
#include <stdexcept>
#include <iostream>

namespace coup {

    General::General(Game& game, const std::string& name) 
        : Player(name, "General", game) {}


    void General::unCoup(Player& other) {
        if (game->getLastAction() != "coup") {
            throw std::runtime_error("No coup was performed last turn!");
        }

        if (game->getLastTarget() != &other) {
            throw std::runtime_error(other.getName() + " was not the target of the last coup!");
        }

        if (game->getLastActionBlocked()) {
            throw std::runtime_error("That coup was already blocked!");
        }

        if (coins < 5) {
            throw std::runtime_error(name + " does not have enough coins to block the coup.");
        }


        removeCoins(5);


        other.revive();

        game->setLastAction(game->getLastDoer(), game->getLastTarget(), "coup", true);

        std::cout << name << " blocked the coup against " << other.getName() << "!\n";
    }

}
