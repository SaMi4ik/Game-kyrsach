
#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <array>
#include <cstddef>

class Menu {
private:
    sf::Font font;

    // Текстуры фона, кнопок, рамок и персонажей
    std::array<sf::Texture, 3> backgroundTextures;
    std::array<sf::Texture, 3> buttonTextures;
    std::array<sf::Texture, 9> frameTextures;
    std::array<sf::Texture, 3> characterTextures;

    std::array<bool, 3> characterLoaded{};

    bool backgroundLoaded = false;
    bool buttonsLoaded = false;
    bool framesLoaded = false;

    void loadTextures();

    void drawBackground(sf::RenderTarget& target) const;

    void drawText(
        sf::RenderTarget& target,
        const std::string& text,
        unsigned int size,
        float x,
        float y,
        sf::Color color = sf::Color::White
    ) const;

    void drawCenteredText(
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

    void drawPanel(
        sf::RenderTarget& target,
        float x,
        float y,
        float width,
        float height
    ) const;

    void drawCharacter(
        sf::RenderTarget& target,
        int index,
        float x,
        float y
    ) const;

    void drawOverlay(sf::RenderTarget& target) const;

public:
    Menu();

    static const sf::String& introStory();

    void drawIntro(
        sf::RenderTarget& target,
        std::size_t visibleCharacters,
        bool cursorVisible
    ) const;

    void drawDistrict(sf::RenderTarget& target, int levelNumber) const;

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
