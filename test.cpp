// gabi.rayman@gmail.com
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.hpp"

#include "Player.hpp"
#include "Governor.hpp"
#include "Spy.hpp"
#include "Baron.hpp"
#include "General.hpp"
#include "Judge.hpp"
#include "Merchant.hpp"
#include "Game.hpp"

using namespace coup;

TEST_CASE("setup") {
    Game game;
    Governor gov(game, "Bartholomew");
    Spy spy(game, "Cedric");
    Baron baron(game, "Aldric");
    General general(game, "Isolde");
    Judge judge(game, "Ethelwulf");
    Merchant merchant(game, "Matilda");

    CHECK(game.activePlayers().size() == 6);
    CHECK(game.currentPlayer()->getName() == "Bartholomew");
}

TEST_CASE("turn order and gather") {
    Game game;
    Governor gov(game, "Bartholomew");
    Spy spy(game, "Cedric");
    Baron baron(game, "Aldric");

    gov.gather(); spy.gather(); baron.gather();

    CHECK(gov.getCoins() == 1);
    CHECK(spy.getCoins() == 1);
    CHECK(baron.getCoins() == 1);

    CHECK_THROWS(spy.gather()); // wrong turn
}

TEST_CASE("tax and block test") {
    Game game;
    Governor gov(game, "Bartholomew");
    Spy spy(game, "Cedric");
    Judge judge(game, "Ethelwulf");

    gov.gather();      // 1
    spy.tax();         // +2
    CHECK(spy.getCoins() == 2);

    CHECK_THROWS(judge.blockBribe(spy)); // nothing to block
    gov.blockTax(spy);                   // undo tax
    CHECK(spy.getCoins() == 0);
}

TEST_CASE("merchant bonus and sanctions") {
    Game game;
    Governor gov(game, "Bartholomew");
    Merchant merchant(game, "Matilda");

    gov.gather();
    merchant.gather();  // 1

    gov.gather();
    merchant.gather();  // 2

    gov.gather();
    merchant.gather();  // 3

    gov.gather();
    merchant.gather();  // 4 + 1 bonus


    CHECK(merchant.getCoins() == 5);

    gov.gather();         // 5
    merchant.sanction(gov); // gets bonus so + 1 he now has 6 then sanction costs 3 so he now has 3 coins
    CHECK_THROWS(gov.tax()); // sanctioned

    gov.arrest(merchant); // check special merchant arrest handling
    CHECK(gov.getCoins() == 5); // stays the same
    CHECK(merchant.getCoins() == 1); // loses two coins to the bank
}

TEST_CASE("coup, uncoup, baron invest") {
    Game game;
    Governor gov(game, "Bartholomew");
    Baron baron(game, "Aldric");
    General general(game, "Isolde");

    gov.gather();
    baron.tax();       // 2
    general.gather();

    gov.gather();
    baron.tax();       // 4
    general.gather();

    gov.gather();
    baron.tax();       // 6
    general.gather();

    gov.gather();
    baron.tax();       // 8
    general.gather();

    gov.gather();
    baron.tax();       // 10
    general.gather();

    gov.gather();
    CHECK(baron.getCoins() == 10);
    CHECK_THROWS(baron.gather()); // too many coins, must coup

    // Coup
    baron.coup(gov);
    CHECK(game.activePlayers().size() == 2);

    // General uncoups
    general.unCoup(gov);
    CHECK(game.activePlayers().size() == 3);
    CHECK(game.activePlayers()[0] == "Bartholomew");

    // Test double undo
    CHECK_THROWS(general.unCoup(gov)); // can't unCoup twice in a row
}

TEST_CASE("Prevent undo spam: only one undo per turn") {
    Game game;
    Spy spy(game, "Cedric");
    Governor gov(game, "Bartholomew");

    spy.tax();               // +2
    CHECK(spy.getCoins() == 2);
    gov.blockTax(spy);       // undo
    CHECK(spy.getCoins() == 0);

    CHECK_THROWS(gov.blockTax(spy)); // cannot undo same thing again
}

TEST_CASE("Arrests, General and Spy, no double arrests") {
    Game game;
    Spy spy(game, "Cedric");
    General general(game, "Isolde");
    Governor gov(game, "Bartholomew");


    spy.gather();
    general.gather(); // 1
    gov.gather();     // 1

    spy.useSpyAbility(gov);

    spy.gather();    
    general.gather(); // 2
    CHECK_THROWS(gov.arrest(general));  // arrest blocked by spy ability

    gov.gather(); // 2     

    spy.gather();         
    general.gather(); // 3 

    // now governor can arrest
    CHECK_NOTHROW(gov.arrest(general)); // general gets his coin back!
    CHECK(gov.getCoins() == 3);   // gets coin so 2 + 1          
    CHECK(general.getCoins() == 3);  // gets his coin back because general!

    // Governor tries to arrest General again
    CHECK_THROWS(spy.arrest(general));    // A person cannot be arrested twice in a row.    
}

