#include "math/MathTerminal.h"
#include "game/Level.h"
#include <SFML/Graphics.hpp>

MathTerminal::MathTerminal(sf::Vector2f position, sf::Vector2f size)
    : InteractiveObject(position, size) {
}

void MathTerminal::interact(Player& player, Level& level) {
    if (!level.isTaskSolved()) {
        level.openMathTask();
    }
}

bool MathTerminal::requiresInput() const {
    return true;
}

void MathTerminal::draw(sf::RenderTarget& target) const {
    sf::RectangleShape shape(size);

    shape.setPosition(position);
    shape.setFillColor(sf::Color::Blue);
    shape.setOutlineColor(sf::Color::White);
    shape.setOutlineThickness(2.f);

    target.draw(shape);
}