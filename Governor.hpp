// gabi.rayman@gmail.com
#pragma once
#include "Player.hpp"

namespace coup {

    class Governor : public Player {
        public:
            Governor(Game& game, const std::string& name);

            void tax() override;
            void blockTax(Player& other);
    };

}