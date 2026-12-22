#pragma once

#include <SFML/Graphics.hpp>
#include "CircuitPreview.h"

void drawInterface(sf::RenderWindow& window);
void drawWire(sf::RenderWindow& window, float x1, float y1, float x2, float y2, sf::Color color);
void drawCircuit(sf::RenderWindow& window, const bool switches[3]);
void drawComponents(sf::RenderWindow& window, const bool switches[3], const bool active[3]);
void drawLabels(sf::RenderWindow& window, const sf::Font& font, const CircuitResult& result, bool doorUnlocked);
void drawDoor(sf::RenderWindow& window, float doorProgress, bool doorUnlocked);
void drawResetButton(sf::RenderWindow& window, const sf::Font& font);
void drawInstruction(sf::RenderWindow& window, const sf::Font& font);
void drawGrid(sf::RenderWindow& window);
void drawScrews(sf::RenderWindow& window);
void drawSwitchStates(sf::RenderWindow& window, const sf::Font& font, const bool switches[3]);
void drawAccessMessage(sf::RenderWindow& window, const sf::Font& font, float doorProgress, bool doorUnlocked);

#include "Board.h"
void drawInventory(sf::RenderWindow&, const sf::Font&, const Board&, const CircuitResult&, sf::Vector2i);
