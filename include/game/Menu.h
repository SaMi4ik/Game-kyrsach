#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class Menu {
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

    void drawButton(
        sf::RenderTarget& target,
        const std::string& text,
        float x,
        float y
    ) const;

    void drawOverlay(sf::RenderTarget& target) const;

public:
    Menu();

    void drawMain(sf::RenderTarget& target) const;
    void drawDifficulty(sf::RenderTarget& target) const;
    void drawCharacterSelection(sf::RenderTarget& target) const;
    void drawPause(sf::RenderTarget& target) const;
    void drawRules(sf::RenderTarget& target) const;

    void drawResults(
        sf::RenderTarget& target,
        int stars,
        bool passed
    ) const;

    void drawVictory(sf::RenderTarget& target) const;
};