#pragma once

#include <SFML/Graphics.hpp>

class GameObject {
protected:
    sf::Vector2f position;
    sf::Vector2f size;

public:
    GameObject(sf::Vector2f position, sf::Vector2f size);

    virtual ~GameObject() = default;

    sf::Vector2f getPosition() const;
    void setPosition(sf::Vector2f position);

    sf::Vector2f getSize() const;
    sf::FloatRect getBounds() const;

    virtual void draw(sf::RenderTarget& target) const = 0;
};