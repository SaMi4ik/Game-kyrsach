#pragma once

#include <SFML/Graphics.hpp>
#include "game/Level.h"

class HUD {
public:
    void draw(sf::RenderTarget& target,
              const Level& level) const;
};