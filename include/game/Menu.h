#pragma once

#include <SFML/Graphics.hpp>
#include "common/Difficulty.h"

class Menu {
public:
    void drawMain(sf::RenderTarget& target) const;

    void drawDifficulty(sf::RenderTarget& target) const;

    void drawPause(sf::RenderTarget& target) const;

    void drawRules(sf::RenderTarget& target) const;

    void drawResults(sf::RenderTarget& target,
                     int stars, bool passed) const;

    void drawVictory(sf::RenderTarget& target) const;
};