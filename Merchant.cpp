// gabi.rayman@gmail.com
#include "Merchant.hpp"
#include "Game.hpp"
#include <stdexcept>
#include <iostream>

namespace coup {

    Merchant::Merchant(Game& game, const std::string& name) 
        : Player(name, "Merchant", game) {}   

}
