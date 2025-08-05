// gabi.rayman@gmail.com
#include "Player.hpp"
#include "Game.hpp"
#include <iostream>
#include <stdexcept>

namespace coup {
    Player::Player(std::string name, std::string role, Game& game) {
        this->name = name;
        this->role = role;
        this->coins = 0;
        this->eliminated = false;
        this->game = &game;
        this->lastAction = "none";
        this->nextArrestBlocked = false;
        this->bribeActive = false;
        this->arrestedPrevious = false;
        this->sanctioned = false;
        this->justCouped = false;

        game.addPlayer(this);
    }

    // =================== actions ========================
    void Player::gather() {
        if (game->currentPlayer() != this) {
            throw std::runtime_error("it's not your turn!");
        }
        if (coins > 9) {
            throw std::runtime_error("you must coup! you have 10+ coins");
        }
        if (sanctioned) {
            throw std::runtime_error("you are sanctioned!");
        }
        if (game->getLastTarget() == this && game->getLastAction() == "sanction") {
            throw std::runtime_error("you are sanctioned!");
        }
        game->startTurnHandler();
        coins += 1;
        lastAction = "gather";
        nextArrestBlocked = false;
        game->setLastAction(this,nullptr,"gather");

        if (bribeActive) {
            bribeActive = false;
            game->endTurnHandler();
            return;
        }

        game->nextTurn();
    }

    void Player::tax() {
        if (game->currentPlayer() != this) {
            throw std::runtime_error("It's not your turn!");
        }
        if (coins > 9) {
            throw std::runtime_error("you must coup! you have 10+ coins");
        }
        if (sanctioned) {
            throw std::runtime_error("you are sanctioned!");
        }
        if (game->getLastTarget() == this && game->getLastAction() == "sanction") {
            throw std::runtime_error("you are sanctioned!");
        }
        game->startTurnHandler();
        coins += 2;
        lastAction = "tax";
        nextArrestBlocked = false;
        game->setLastAction(this,nullptr,"tax");

        if (bribeActive) {
            bribeActive = false;
            game->endTurnHandler();
            return;
        }

        game->nextTurn();
    }

    void Player::bribe() {
        if (game->currentPlayer() != this) {
            throw std::runtime_error("It's not your turn!");
        }
        if (coins > 9) {
            throw std::runtime_error("you must coup! you have 10+ coins");
        }
        if (coins < 4) {
            throw std::runtime_error(name + " does not have enough coins to bribe.");
        }
        game->startTurnHandler();
        coins -= 4;
        bribeActive = true;
        game->setLastAction(this,nullptr,"bribe");
    }

    void Player::arrest(Player& other) {
        if (nextArrestBlocked) {
            throw std::runtime_error("you cannot arrest, you were blocked by a spy!");
        }
        if (game->currentPlayer() != this) {
            throw std::runtime_error("it's not your turn!");
        }
        if (coins > 9) {
            throw std::runtime_error("you must coup! you have 10+ coins");
        }
        if (!other.isAlive()) {
            throw std::runtime_error("cannot arrest a player who is already eliminated.");
        }

        if (other.arrestedPrevious) {
            throw std::runtime_error("cannot arrest a player who was arrested last turn!");
        }

        game->startTurnHandler();

        if (other.role == "Merchant") {
            if (other.coins > 2) {
                other.coins -= 2;
            } else {
                other.coins = 0;
            }

            lastAction = "arrest";
            game->setLastAction(this,&other,"arrest");


            if (bribeActive) {
                bribeActive = false;
                game->endTurnHandler();
                other.arrestedPrevious = true;
                return;
            }

            game->nextTurn();
            other.arrestedPrevious = true;
            return;
        }

        if (other.coins > 0) {
            other.removeCoins(1);
            this->addCoins(1);
        } else {
            std::cout << other.getName() << " has no coins to arrest.\n";
        }

        if (other.role == "General") {
            other.addCoins(1);
        }

        lastAction = "arrest";
        game->setLastAction(this,&other,"arrest");

        if (bribeActive) {
            bribeActive = false;
            game->endTurnHandler();
            other.arrestedPrevious = true;
            return;
        }

        game->nextTurn();
        other.arrestedPrevious = true;
    }

    void Player::sanction(Player& other) {
        if (game->currentPlayer() != this) {
            throw std::runtime_error("It's not your turn!");
        }
        if (coins > 9) {
            throw std::runtime_error("you must coup! you have 10+ coins");
        }
        if (coins < 3) {
            throw std::runtime_error(name + " does not have enough coins to sanction.");
        }

        game->startTurnHandler();

        coins -= 3;
        lastAction = "sanction";
        nextArrestBlocked = false;
        other.sanctioned = true;
        game->setLastAction(this,&other,"sanction");

        if (bribeActive) {
            bribeActive = false;
            game->endTurnHandler();
            other.sanctioned = true;
            return;
        }

        game->nextTurn();
        other.sanctioned = true;
    }

    void Player::coup(Player& other) {
        if (game->currentPlayer() != this) {
            throw std::runtime_error("It's not your turn!");
        }
        if (coins < 7) {
            throw std::runtime_error(name + " does not have enough coins to perform a coup.");
        }
        if (!other.isAlive()) {
            throw std::runtime_error("Cannot coup a player who is already eliminated.");
        }

        game->startTurnHandler();
        
        coins -= 7;
        other.eliminateFromGame();
        
        lastAction = "coup";
        nextArrestBlocked = false;
        game->setLastAction(this,&other,"coup");
        

        if (bribeActive) {
            bribeActive = false;
            game->endTurnHandler();
            other.justCouped = true;
            return;
        }

        game->nextTurn();
        other.justCouped = true;
    }

    // =================== getters and setters ========================
    std::string Player::getName() const {
        return name;
    }

    std::string Player::getRole() const {
        return role;
    }

    int Player::getCoins() const {
        return coins;
    }

    std::string Player::getLastAction() const {
        return lastAction;
    }


    bool Player::isAlive() const {
        return !eliminated;
    }

    void Player::addCoins(int amount) {
        coins += amount;
    }

    void Player::removeCoins(int amount) {
        if (coins < amount) {
            throw std::runtime_error(name + " does not have enough coins.");
        }
        coins -= amount;
    }

    void Player::blockNextArrest() {
        nextArrestBlocked = true;
    }

    void Player::resetArrestedFlag() {
        arrestedPrevious = false;
    }

    bool Player::isSanctioned() {
        return sanctioned;
    }

    void Player::resetSanctionedFlag() {
        sanctioned = false;
    }

    void Player::resetJustCoupedFlag() {
        justCouped = false;
    }

    void Player::eliminateFromGame() {
        eliminated = true;
    }

    void Player::revive() {
        eliminated = false;
    }

    void Player::cancelBribe() {
        bribeActive = false;
    }

}