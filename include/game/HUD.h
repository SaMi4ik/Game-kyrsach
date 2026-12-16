#pragma once

#include <SFML/Graphics.hpp>
#include <string>

#include "game/Level.h"

class HUD {
private:
    sf::Font font;

    void drawText(
        sf::RenderTarget& target,
        const std::string& text,
        unsigned int size,
        float x,
        float y,
        sf::Color color = sf::Color::White
    ) const;

    void drawMathTask(
        sf::RenderTarget& target,
        const Level& level
    ) const;

public:
    HUD();

    void draw(
        sf::RenderTarget& target,
        const Level& level
    ) const;
};