// gabi.rayman@gmail.com
#include "Baron.hpp"
#include "Game.hpp"
#include <stdexcept>
#include <iostream>

namespace coup {

    Baron::Baron(Game& game, const std::string& name) 
        : Player(name, "Baron", game) {}

    void Baron::tax() {
        if (game->currentPlayer() != this) {
            throw std::runtime_error("It's not your turn!");
        }
        if (coins > 9) {
            throw std::runtime_error("you must coup! you have 10+ coins");
        }

        nextArrestBlocked = false;

        if (sanctioned) {
            addCoins(1); 
            game->setLastAction(this, nullptr, "sanctionedTax");
            if (bribeActive) {
                bribeActive = false;
                game->endTurnHandler();
                return;
            }
            game->nextTurn();
            return;
        }

        addCoins(2);
        game->setLastAction(this, nullptr, "tax");

        if (bribeActive) {
            bribeActive = false;
            game->endTurnHandler();
            return;
        }

        game->nextTurn();
    }

    void Baron::gather() {
        if (game->currentPlayer() != this) {
            throw std::runtime_error("It's not your turn!");
        }
        if (coins > 9) {
            throw std::runtime_error("you must coup! you have 10+ coins");
        }

        nextArrestBlocked = false;

        if (sanctioned) {
            addCoins(1);  // Compensation due to being sanctioned
            game->setLastAction(this, nullptr, "gather");

            if (bribeActive) {
                bribeActive = false;
                game->endTurnHandler();
                return;
            }

            game->nextTurn();
            return;
        }

        addCoins(1);
        game->setLastAction(this, nullptr, "gather");

        if (bribeActive) {
            bribeActive = false;
            game->endTurnHandler();
            return;
        }

        game->nextTurn();
    }

    void Baron::invest() {
        if (game->currentPlayer() != this) {
            throw std::runtime_error("It's not your turn!");
        }
        if (coins > 9) {
            throw std::runtime_error("you must coup! you have 10+ coins");
        }
        if (coins < 3) {
            throw std::runtime_error(name + " does not have enough coins to invest.");
        }
        coins += 3;
        game->setLastAction(this,nullptr,"invest");

        if (bribeActive) {
            bribeActive = false;
            game->endTurnHandler();
            return;
        }

        game->nextTurn();
    }

}
