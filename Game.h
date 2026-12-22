#pragma once

#include <SFML/Graphics.hpp>
#include "CircuitPreview.h"

void handleSwitchClick(sf::Vector2i mousePosition, bool switches[3]);
#include "Board.h"
void updateDoor(float& doorProgress, bool doorUnlocked, float deltaTime);
void resetCircuit(bool switches[3]);
bool isResetClicked(sf::Vector2i mousePosition);