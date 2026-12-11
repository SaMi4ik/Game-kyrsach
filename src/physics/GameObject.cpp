#include "physics/GameObject.h"

GameObject::GameObject(sf::Vector2f position, sf::Vector2f size)
    : position(position), size(size) {
}

sf::Vector2f GameObject::getPosition() const {
    return position;
}

void GameObject::setPosition(sf::Vector2f position) {
    this->position = position;
}

sf::Vector2f GameObject::getSize() const {
    return size;
}

sf::FloatRect GameObject::getBounds() const {
    return sf::FloatRect(position, size);
}