// gabi.rayman@gmail.com
// here I used chatgpt, I gave him my classes and main, and asked him to make a gui using the game logic. then tweaked it to make sure it worked more or less like I wanted to
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include <vector>
#include <memory>
#include <map>
#include <functional>
#include "Game.hpp"
#include "Governor.hpp"
#include "Spy.hpp"
#include "Baron.hpp"
#include "General.hpp"
#include "Judge.hpp"
#include "Merchant.hpp"

using namespace coup;
using namespace std;

struct GUIPlayer {
    unique_ptr<Player> ptr;
    string role;
    string name;
};

int main() {
    Game game;
    vector<GUIPlayer> guiPlayers;
    string message = "Welcome to Coup!";

    map<string, function<Player*(Game&, const string&)>> roleFactory = {
        {"Governor", [](Game& g, const string& n) { return new Governor(g, n); }},
        {"Spy",      [](Game& g, const string& n) { return new Spy(g, n); }},
        {"Baron",    [](Game& g, const string& n) { return new Baron(g, n); }},
        {"General",  [](Game& g, const string& n) { return new General(g, n); }},
        {"Judge",    [](Game& g, const string& n) { return new Judge(g, n); }},
        {"Merchant", [](Game& g, const string& n) { return new Merchant(g, n); }}
    };

    vector<string> roleNames = {"Governor", "Spy", "Baron", "General", "Judge", "Merchant"};

    sf::RenderWindow window(sf::VideoMode(800, 600), "Coup GUI");
    sf::Font font;
    font.loadFromFile("arial.ttf");

    sf::Text msgText("", font, 16);
    msgText.setPosition(20, 550);
    msgText.setFillColor(sf::Color::Yellow);

    sf::Text title("Coup GUI", font, 24);
    title.setPosition(330, 10);

    sf::RectangleShape addBtn(sf::Vector2f(120, 30));
    addBtn.setPosition(20, 60);
    addBtn.setFillColor(sf::Color(100, 250, 100));
    sf::Text addText("Add Player", font, 16);
    addText.setPosition(30, 65);

    sf::RectangleShape winnerBtn(sf::Vector2f(120, 30));
    winnerBtn.setPosition(160, 60);
    winnerBtn.setFillColor(sf::Color(200, 200, 100));
    sf::Text winnerText("Show Winner", font, 16);
    winnerText.setPosition(165, 65);

    bool showAddPlayerPopup = false;
    bool showCoupPopup = false;
    int coupInitiatorIndex = -1;
    string newPlayerName = "";
    string selectedRole = "Governor";

    sf::RectangleShape inputBox(sf::Vector2f(200, 30));
    inputBox.setPosition(300, 250);
    inputBox.setFillColor(sf::Color::White);
    sf::Text inputText("", font, 16);
    inputText.setPosition(305, 255);
    inputText.setFillColor(sf::Color::Black);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (showAddPlayerPopup && event.type == sf::Event::TextEntered) {
                if (event.text.unicode == 8 && !newPlayerName.empty()) {
                    newPlayerName.pop_back();
                } else if (event.text.unicode < 128 && isprint(event.text.unicode)) {
                    newPlayerName += static_cast<char>(event.text.unicode);
                }
            } else if (!showAddPlayerPopup && !showCoupPopup && event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));

                if (addBtn.getGlobalBounds().contains(mouse)) {
                    showAddPlayerPopup = true;
                    newPlayerName.clear();
                    selectedRole = "Governor";
                }

                if (winnerBtn.getGlobalBounds().contains(mouse)) {
                    try {
                        message = "Winner: " + game.winner();
                    } catch (exception& e) {
                        message = e.what();
                    }
                }

                for (size_t i = 0; i < guiPlayers.size(); ++i) {
                    int y = 110 + i * 90;
                    if (!guiPlayers[i].ptr->isAlive()) continue;

                    auto btn = [&](int xOff, const string& label, auto action) {
                        sf::FloatRect bounds(xOff, y + 25, 70, 25);
                        if (bounds.contains(mouse)) {
                            try {
                                action();
                                message = label + " succeeded.";
                            } catch (exception& e) {
                                message = e.what();
                            }
                        }
                    };

                    btn(300, "Gather", [&]() { guiPlayers[i].ptr->gather(); });
                    btn(380, "Tax", [&]() { guiPlayers[i].ptr->tax(); });
                    btn(460, "Coup", [&]() {
                        showCoupPopup = true;
                        coupInitiatorIndex = static_cast<int>(i);
                    });
                }
            }

            if (showAddPlayerPopup && event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                for (size_t i = 0; i < roleNames.size(); ++i) {
                    sf::FloatRect roleBtnRect(300 + i * 70, 300, 60, 30);
                    if (roleBtnRect.contains(mouse)) {
                        selectedRole = roleNames[i];
                    }
                }
                sf::FloatRect confirmBtn(350, 350, 100, 30);
                if (confirmBtn.contains(mouse)) {
                    if (roleFactory.find(selectedRole) != roleFactory.end()) {
                        try {
                            GUIPlayer gp;
                            gp.ptr.reset(roleFactory[selectedRole](game, newPlayerName));
                            gp.role = selectedRole;
                            gp.name = newPlayerName;
                            guiPlayers.push_back(move(gp));
                            message = "Player added.";
                        } catch (exception& e) {
                            message = e.what();
                        }
                    } else {
                        message = "Invalid role.";
                    }
                    showAddPlayerPopup = false;
                }
            }

            if (showCoupPopup && event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                for (size_t i = 0; i < guiPlayers.size(); ++i) {
                    int y = 150 + static_cast<int>(i) * 30;
                    sf::FloatRect targetRect(250, y, 300, 25);
                    if (targetRect.contains(mouse)) {
                        try {
                            guiPlayers[coupInitiatorIndex].ptr->coup(*guiPlayers[i].ptr);
                            message = guiPlayers[coupInitiatorIndex].name + " couped " + guiPlayers[i].name;
                        } catch (exception& e) {
                            message = e.what();
                        }
                        showCoupPopup = false;
                        break;
                    }
                }
            }
        }

        window.clear(sf::Color(30, 30, 30));
        window.draw(title);
        window.draw(addBtn); window.draw(addText);
        window.draw(winnerBtn); window.draw(winnerText);

        for (size_t i = 0; i < guiPlayers.size(); ++i) {
            int y = 110 + i * 90;
            if (!guiPlayers[i].ptr->isAlive()) continue;
            sf::Text t(guiPlayers[i].name + " (" + guiPlayers[i].role + ") - " + to_string(guiPlayers[i].ptr->getCoins()) + " coins", font, 16);
            t.setPosition(20, y);
            window.draw(t);

            sf::RectangleShape btn(sf::Vector2f(70, 25));
            vector<string> labels = {"Gather", "Tax", "Coup"};
            for (size_t j = 0; j < labels.size(); ++j) {
                btn.setPosition(300 + j * 80, y + 25);
                btn.setFillColor(sf::Color(100, 100 + 50 * j, 200));
                sf::Text txt(labels[j], font, 14);
                txt.setPosition(305 + j * 80, y + 28);
                window.draw(btn);
                window.draw(txt);
            }
        }

        if (showAddPlayerPopup) {
            sf::RectangleShape popup(sf::Vector2f(500, 150));
            popup.setPosition(150, 220);
            popup.setFillColor(sf::Color(200, 200, 200));
            window.draw(popup);

            sf::Text popupTitle("Add Player", font, 18);
            popupTitle.setPosition(330, 225);
            popupTitle.setFillColor(sf::Color::Black);
            window.draw(popupTitle);

            window.draw(inputBox);
            inputText.setString(newPlayerName);
            window.draw(inputText);

            for (size_t i = 0; i < roleNames.size(); ++i) {
                sf::RectangleShape roleBtn(sf::Vector2f(60, 30));
                roleBtn.setPosition(300 + i * 70, 300);
                roleBtn.setFillColor(roleNames[i] == selectedRole ? sf::Color::Blue : sf::Color::White);
                sf::Text txt(roleNames[i], font, 12);
                txt.setPosition(305 + i * 70, 305);
                txt.setFillColor(roleNames[i] == selectedRole ? sf::Color::White : sf::Color::Black);
                window.draw(roleBtn);
                window.draw(txt);
            }

            sf::RectangleShape confirm(sf::Vector2f(100, 30));
            confirm.setPosition(350, 350);
            confirm.setFillColor(sf::Color(100, 200, 100));
            sf::Text confirmTxt("Create", font, 14);
            confirmTxt.setPosition(370, 355);
            window.draw(confirm);
            window.draw(confirmTxt);
        }

        if (showCoupPopup) {
            sf::RectangleShape popup(sf::Vector2f(400, 300));
            popup.setPosition(200, 100);
            popup.setFillColor(sf::Color(220, 220, 220));
            window.draw(popup);

            sf::Text title("Choose a target to coup:", font, 16);
            title.setPosition(220, 110);
            title.setFillColor(sf::Color::Black);
            window.draw(title);

            for (size_t i = 0; i < guiPlayers.size(); ++i) {
                if (i == coupInitiatorIndex || !guiPlayers[i].ptr->isAlive()) continue;
                sf::RectangleShape targetBtn(sf::Vector2f(300, 25));
                targetBtn.setPosition(250, 150 + static_cast<int>(i) * 30);
                targetBtn.setFillColor(sf::Color(180, 100, 100));
                sf::Text name(guiPlayers[i].name, font, 14);
                name.setPosition(260, 155 + static_cast<int>(i) * 30);
                name.setFillColor(sf::Color::White);
                window.draw(targetBtn);
                window.draw(name);
            }
        }

        msgText.setString(message);
        window.draw(msgText);
        window.display();
    }
    return 0;
}