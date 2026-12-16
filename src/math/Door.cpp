#include "math/Door.h"
#include "game/Level.h"
#include <SFML/Graphics.hpp>

Door::Door(sf::Vector2f position, sf::Vector2f size)
    : InteractiveObject(position, size) {
}

void Door::interact(Player& player, Level& level) {
    level.tryFinish();
}

bool Door::requiresInput() const {
    return true;
}

void Door::draw(sf::RenderTarget& target) const {
    sf::RectangleShape shape(size);

    shape.setPosition(position);
    shape.setFillColor(sf::Color::Green);
    shape.setOutlineColor(sf::Color::White);
    shape.setOutlineThickness(2.f);

    target.draw(shape);
}