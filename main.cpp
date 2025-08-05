// gabi.rayman@gmail.com
#include "Player.hpp"
#include "Governor.hpp"
#include "Spy.hpp"
#include "Baron.hpp"
#include "General.hpp"
#include "Judge.hpp"
#include "Merchant.hpp"
#include "Game.hpp"

#include <iostream>
#include <vector>
#include <exception>

using namespace std;
using namespace coup;

int main() {
    Game game;

    Governor governor(game, "Moses");
    Spy spy(game, "George");
    Baron baron(game, "Kaladin");
    General general(game, "Dalinar");
    Judge judge(game, "Stuart");
    Merchant merchant(game, "Abdul");

    vector<string> names = game.activePlayers();
    for (const string& name : names) {
        cout << name << endl;
    }

    cout << "Current turn: " << game.currentPlayer()->getName() << endl;

    governor.gather();
    spy.gather();
    baron.gather();
    general.gather();
    judge.gather();
    merchant.gather();

    try {
        spy.gather();
    } catch (const exception& e) {
        cerr << e.what() << endl;
    }

    governor.gather();
    spy.tax();

    try {
        judge.blockBribe(governor);
    } catch (const exception& e) {
        cerr << e.what() << endl;
    }

    cout << "Coins (Gov): " << governor.getCoins() << endl;
    cout << "Coins (Spy): " << spy.getCoins() << endl;

    governor.blockTax(spy);
    cout << "spys coins after governers tax block: " << spy.getCoins() << endl;

    baron.tax();
    general.gather();
    judge.gather();
    merchant.gather();

    cout << "Baron coins: " << baron.getCoins() << endl;

    governor.tax();
    spy.gather();
    baron.invest();
    general.gather();
    judge.gather();
    merchant.gather();

    cout << "Baron coins: " << baron.getCoins() << endl;

    governor.tax();
    spy.gather();
    baron.gather();
    general.gather();
    judge.gather();
    merchant.gather();

    governor.tax();
    spy.gather();
    cout << "Baron coins before coup: " << baron.getCoins() << endl;
    baron.coup(governor);

    general.gather();
    judge.gather();
    cout << "Merchants coins before turn: " << merchant.getCoins() << endl;
    merchant.gather();
    cout << "Merchants coins after turn: " << merchant.getCoins() << endl;

    vector<string> survivors = game.activePlayers();
    for (const string& name : survivors) {
        cout << name << endl;
    }

    return 0;
}
