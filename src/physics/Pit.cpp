
#include "physics/Pit.h"

// Конструктор пропасти
Pit::Pit(sf::Vector2f position, sf::Vector2f size)
    : Trap(position, size) {
}

// Отрисовка пропасти
void Pit::draw(sf::RenderTarget& target) const {
    sf::RectangleShape shape(size);

    shape.setPosition(position);
    shape.setFillColor(sf::Color::Black);

    target.draw(shape);
}
