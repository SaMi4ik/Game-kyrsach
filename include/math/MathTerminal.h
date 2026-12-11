#pragma once

#include "physics/InteractiveObject.h"

class MathTerminal : public InteractiveObject {
public:
    MathTerminal(sf::Vector2f position, sf::Vector2f size);

    void interact(Player& player, Level& level) override;
    bool requiresInput() const override;
    void draw(sf::RenderTarget& target) const override;
};