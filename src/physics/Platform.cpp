
#include "physics/Platform.h"

Platform::Platform(sf::Vector2f position, sf::Vector2f size)
    : GameObject(position, size) {
}

void Platform::draw(sf::RenderTarget& target) const {
    sf::RectangleShape shape(size);
    shape.setPosition(position);
    shape.setFillColor(sf::Color(100, 100, 100));
    target.draw(shape);
}
