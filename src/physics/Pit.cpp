

#include "physics/Pit.h"

// Конструктор пропасти
Pit::Pit(sf::Vector2f position, sf::Vector2f size)
    : Trap(position, size) {
}

// Отрисовка пропасти
void Pit::draw(sf::RenderTarget& target) const {

    // Верхняя часть разрыва между платформами
    float topOffset = 30.f;

    sf::RectangleShape shape({
        size.x,
        size.y + topOffset
    });

    shape.setPosition({
        position.x,
        position.y - topOffset
    });

    shape.setFillColor(sf::Color(6, 9, 17));

    target.draw(shape);

    // Левая стенка пропасти
    sf::RectangleShape leftWall({
        6.f,
        size.y + topOffset
    });

    leftWall.setPosition({
        position.x,
        position.y - topOffset
    });

    leftWall.setFillColor(sf::Color(15, 25, 35));

    target.draw(leftWall);

    // Правая стенка пропасти
    sf::RectangleShape rightWall({
        6.f,
        size.y + topOffset
    });

    rightWall.setPosition({
        position.x + size.x - 6.f,
        position.y - topOffset
    });

    rightWall.setFillColor(sf::Color(15, 25, 35));

    target.draw(rightWall);
}
