// gabi.rayman@gmail.com
#pragma once
#include <vector>
#include <string>
#include "Player.hpp"

namespace coup {

    class Game {
    private:
        std::vector<Player*> players;
        int currentIndex;
        bool gameOver;
        Player* lastActionPlayer = nullptr;
        Player* lastActionTarget = nullptr;
        std::string lastAction = "none";
        bool actionBlocked = false;

    public:
        Game(); // constructor

        void addPlayer(Player* player);
        Player* currentPlayer() const;
        void nextTurn();

        std::vector<std::string> activePlayers() const;
        std::string winner() const;

        void setLastAction(Player* doer, Player* target, const std::string action, bool blocked = false);

        Player* getLastDoer();
        Player* getLastTarget();
        std::string getLastAction();
        bool getLastActionBlocked();

        int getPlayerCount() const;

        void startTurnHandler();
        void endTurnHandler();

        bool isOver();
    };

}
