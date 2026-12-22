#include "Game.h"

void handleSwitchClick(sf::Vector2i mousePosition, bool switches[3])
{
    float switchPositions[3] = { 380, 520, 660 };

    for (int i = 0; i < 3; i++)
    {
        if (mousePosition.x >= switchPositions[i] - 25)
        {
            if (mousePosition.x <= switchPositions[i] + 25)
            {
                if (mousePosition.y >= 270)
                {
                    if (mousePosition.y <= 340)
                    {
                        switches[i] = !switches[i];
                    }
                }
            }
        }
    }
}

void updateDoor(float& doorProgress, bool doorUnlocked, float deltaTime)
{
    float doorSpeed = 1.5f;

    if (doorUnlocked)
    {
        doorProgress = doorProgress + doorSpeed * deltaTime;

        if (doorProgress > 1.0f)
        {
            doorProgress = 1.0f;
        }
    }
    else
    {
        doorProgress = doorProgress - doorSpeed * deltaTime;

        if (doorProgress < 0.0f)
        {
            doorProgress = 0.0f;
        }
    }
}

void resetCircuit(bool switches[3])
{
    for (int i = 0; i < 3; i++)
    {
        switches[i] = false;
    }
}

bool isResetClicked(sf::Vector2i mousePosition)
{
    if (mousePosition.x >= 600)
    {
        if (mousePosition.x <= 710)
        {
            if (mousePosition.y >= 85)
            {
                if (mousePosition.y <= 125)
                {
                    return true;
                }
            }
        }
    }

    return false;
}

