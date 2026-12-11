#pragma once

#include "physics/GameObject.h"

class Player;
class Level;

class InteractiveObject : public GameObject {
public:
    InteractiveObject(sf::Vector2f position,
                      sf::Vector2f size);

    virtual void interact(Player& player, Level& level) = 0;

    virtual bool requiresInput() const = 0;
};