#pragma once

#include "physics/InteractiveObject.h"

class Coin : public InteractiveObject {
private:
    bool collected = false;

public:
    Coin(sf::Vector2f position, sf::Vector2f size);

    bool isCollected() const;
    void reset();

    void interact(Player& player, Level& level) override;
    bool requiresInput() const override;
    void draw(sf::RenderTarget& target) const override;
};