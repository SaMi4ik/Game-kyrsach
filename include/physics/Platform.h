#pragma once

#include "physics/GameObject.h"

class Platform : public GameObject {
public:
    Platform(sf::Vector2f position, sf::Vector2f size);

    void draw(sf::RenderTarget& target) const override;
};