// gabi.rayman@gmail.com
#include "Governor.hpp"
#include "Game.hpp"
#include <stdexcept>
#include <iostream>

namespace coup {

    Governor::Governor(Game& game, const std::string& name) 
        : Player(name, "Governor", game) {}

    void Governor::tax() {
        if (game->currentPlayer() != this) {
            throw std::runtime_error("It's not your turn!");
        }
        if (coins > 9) {
            throw std::runtime_error("you must coup! you have 10+ coins");
        }
        if (sanctioned) {
            throw std::runtime_error("you are sanctioned!");
        }
        coins += 3;
        lastAction = "tax";
        nextArrestBlocked = false;
        game->setLastAction(this, nullptr, "tax");

        if (bribeActive) {
            bribeActive = false;
            game->endTurnHandler();
            return;
        }

        game->nextTurn();
    }

    void Governor::blockTax(Player& other) {
        if (game->getLastDoer() != &other) {
            throw std::runtime_error(other.getName() + " did not go last turn");
        }
        if (game->getLastAction() != "tax" && game->getLastAction() != "sanctionedTax") {
            throw std::runtime_error(other.getName() + "'s last action was not tax — cannot block");
        }
        if (game->getLastActionBlocked()) {
            throw std::runtime_error(other.getName() + "'s last action was already blocked!");
        }
        
        std::cout << name << " blocks " << other.getName() << "'s tax\n";
        
        if (game->getLastAction() == "sanctionedTax") {
            other.removeCoins(1);
            game->setLastAction(game->getLastDoer(), game->getLastTarget(), "sanctionedTax", true);
        } else {
            other.removeCoins(2);
            game->setLastAction(game->getLastDoer(), game->getLastTarget(), "tax", true);
        }
    }

}
