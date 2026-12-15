#include "math/Coin.h"
#include "game/Level.h"
#include <SFML/Graphics.hpp>

Coin::Coin(sf::Vector2f position, sf::Vector2f size)
    : InteractiveObject(position, size) {
}

bool Coin::isCollected() const {
    return collected;
}

void Coin::reset() {
    collected = false;
}

void Coin::interact(Player& player, Level& level) {
    if (!collected) {
        collected = true;
        level.collectCoin();
    }
}

bool Coin::requiresInput() const {
    return false;
}

void Coin::draw(sf::RenderTarget& target) const {
    if (collected)
        return;

    sf::CircleShape shape(1.f);

    shape.setScale({size.x / 2.f, size.y / 2.f});
    shape.setPosition(position);
    shape.setFillColor(sf::Color::Yellow);

    target.draw(shape);
}