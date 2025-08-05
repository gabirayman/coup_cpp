// gabi.rayman@gmail.com
#pragma once
#include "Player.hpp"

namespace coup {

class Spy : public Player {
    public:
        Spy(Game& game, const std::string& name);
        void useSpyAbility(Player& target);
    };

}
