// gabi.rayman@gmail.com
#pragma once
#include <string>

namespace coup{
    class Game;
    class Player {
        protected:
            std::string name;
            std::string role;
            int coins;
            bool eliminated;
            Game* game;
            std::string lastAction;
            bool nextArrestBlocked;
            bool bribeActive;
            bool arrestedPrevious;
            bool sanctioned;
            bool justCouped;
        public:
            Player(std::string name, std::string role, Game& game);
            virtual ~Player() = default;
            
            virtual void gather(); 
            virtual void tax();    
            virtual void bribe();  
            virtual void arrest(Player& other);
            virtual void sanction(Player& other);
            virtual void coup(Player& other);

            void cancelBribe();

            std::string getName() const;
            std::string getRole() const;
            std::string getLastAction() const;
            int getCoins() const;
            bool isAlive() const;

            void addCoins(int amount);
            void removeCoins(int amount);
            void blockNextArrest();
            void resetArrestedFlag();
            void resetSanctionedFlag();
            void resetJustCoupedFlag();
            bool isSanctioned();
            void eliminateFromGame();
            void revive();
        };
}