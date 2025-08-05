// gabi.rayman@gmail.com
#pragma once
#include "Player.hpp"

namespace coup {

    class Baron : public Player {
        public:
            Baron(Game& game, const std::string& name);

            void tax() override;
            void gather() override;
            void invest();
    };

}