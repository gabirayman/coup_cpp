// gabi.rayman@gmail.com
#include "Game.hpp"
#include <stdexcept>
#include <iostream>

namespace coup {

    Game::Game() {
        currentIndex = 0;
        gameOver = false;
    }

    void Game::addPlayer(Player* player) {
        if (gameOver) {
            throw std::runtime_error("cant add players after the game has ended");
        }
        players.push_back(player);
    }

    Player* Game::currentPlayer() const {
        if (players.empty()) {
            throw std::runtime_error("no players in the game");
        }

        Player* p = players[currentIndex];

        return p;
    }

    void Game::nextTurn() {
        if (players.empty()) {
            throw std::runtime_error("No players in the game");
        }

        size_t nextIndex = currentIndex;
        size_t steps = 0;  // count how many players we've checked

        while (steps < players.size() - 1) {  // exclude current player
            // Advance index
            if (nextIndex == players.size() - 1) {
                nextIndex = 0;
            } else {
                nextIndex++;
            }

            // Check if the player is alive
            if (players[nextIndex]->isAlive()) {
                currentIndex = nextIndex;
                endTurnHandler();
                return;
            }

            steps++;
        }

        gameOver = true;
    }

    std::vector<std::string> Game::activePlayers() const {
        std::vector<std::string> names;
        for (Player* p : players) {
            if (p->isAlive()) {
                names.push_back(p->getName());
            }
        }
        return names;
    }

    std::string Game::winner() const {
        int aliveCount = 0;
        std::string winnerName;

        for (Player* p : players) {
            if (p->isAlive()) {
                aliveCount++;
                winnerName = p->getName();
            }
        }

        if (aliveCount == 1) {
            return winnerName;
        }

        throw std::runtime_error("Game is still in progress.");
    }

    int Game::getPlayerCount() const {
        return players.size();
    }

    bool Game::isOver() {
        return gameOver;
    }

    void Game::setLastAction(Player* doer, Player* target, const std::string action, bool blocked) {
        lastActionPlayer = doer;
        lastActionTarget = target;
        lastAction = action;
        actionBlocked = blocked;
    }

    Player* Game::getLastDoer() {
        return lastActionPlayer;
    }
    Player* Game::getLastTarget() {
        return lastActionTarget;
    }
    std::string Game::getLastAction() {
        return lastAction;
    }
    bool Game::getLastActionBlocked() {
        return actionBlocked;
    }

    void Game::startTurnHandler() {
        Player* currentP = currentPlayer();
        if (currentP->getRole() == "Merchant" && currentP->getCoins() > 2) {
            currentP->addCoins(1);
        }
    }

    void Game::endTurnHandler() {
        for (Player* p : players) {
            p->resetArrestedFlag();
            p->resetJustCoupedFlag();
        }

        Player* currentP = currentPlayer();
        if (currentP->isSanctioned()) {
            currentP->resetSanctionedFlag();
        }
    }

}
