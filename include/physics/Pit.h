#pragma once

#include "physics/Trap.h"

class Pit : public Trap {
public:
    Pit(sf::Vector2f position, sf::Vector2f size);

    void draw(sf::RenderTarget& target) const override;
};