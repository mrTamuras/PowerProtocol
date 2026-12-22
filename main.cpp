#include <SFML/Graphics.hpp>
#include "Interface.h"
#include "Game.h"
#include "CircuitPreview.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 800, 950 }), "Power Protocol", sf::Style::Titlebar | sf::Style::Close);

    window.setFramerateLimit(60);

    sf::Font font;

    if (!font.openFromFile("assets/fonts/arial.ttf"))
    {
        return -1;
    }

    Board board;
    float doorProgress = 0;
    sf::Clock clock;
    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                break;
            }
            if (event->is<sf::Event::FocusLost>()) board.cancel();
            if (auto key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::R) board = {};
                if (key->code == sf::Keyboard::Key::Escape) board.cancel();
            }
            if (auto press = event->getIf<sf::Event::MouseButtonPressed>()) {
                auto p = press->position;
                if (press->button == sf::Mouse::Button::Left) {
                    if (isResetClicked(p)) board = {};
                    else {
                        handleSwitchClick(p,board.switches);
                        board.grab(p.x,p.y);
                    }
                } else if (press->button == sf::Mouse::Button::Right) {
                    int i = Board::socket(p.x,p.y);
                    if (board.held) board.cancel();
                    else if (i>=0) board.slots[i]=0;
                }
            }
            if (auto release = event->getIf<sf::Event::MouseButtonReleased>())
                if (release->button == sf::Mouse::Button::Left)
                    board.drop(release->position.x,release->position.y);
        }
        if (!window.isOpen()) break;
        if (board.held && !sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) board.cancel();
        const auto result = board.solve();
        bool active[3]{};
        for (int i=0;i<3;++i) active[i] = result.branchCurrent[i]>0;
        bool doorUnlocked = checkDoor(result);
        updateDoor(doorProgress, doorUnlocked, deltaTime);

        window.clear(sf::Color(20, 25, 30));

        drawInterface(window);
        drawScrews(window);
        drawGrid(window);
        drawCircuit(window, active);
        drawComponents(window, board.switches, active);
        drawLabels(window, font, result, doorUnlocked);
        drawSwitchStates(window, font, board.switches);
        drawDoor(window, doorProgress, doorUnlocked);
        drawAccessMessage(window, font, doorProgress, doorUnlocked);
        drawResetButton(window, font);
        drawInstruction(window, font);

        drawInventory(window,font,board,result,sf::Mouse::getPosition(window));
        window.display();
    }

    return 0;
}

