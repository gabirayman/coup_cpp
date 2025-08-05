// gabi.rayman@gmail.com
#include "Spy.hpp"
#include "Game.hpp"
#include <iostream>
#include <stdexcept>

namespace coup {

    Spy::Spy(Game& game, const std::string& name)
        : Player(name, "Spy", game) {}

    void Spy::useSpyAbility(Player& target) {
        if (!this->isAlive()) {
            throw std::runtime_error("target player is eliminated");
        }
        std::cout << target.getName() << " has " << target.getCoins() << " coins.\n";
        target.blockNextArrest();
    }

}
