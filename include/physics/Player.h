#pragma once

#include "physics/GameObject.h"
#include "common/Config.h"

class Player : public GameObject {
private:
    sf::Vector2f velocity{0.f, 0.f};
    int lives = Config::MAX_LIVES;
    bool onGround = false;

public:
    Player(sf::Vector2f position, sf::Vector2f size);

    void update(float deltaTime);
    void move(float direction);
    void jump();

    sf::Vector2f getVelocity() const;
    void setVelocity(sf::Vector2f velocity);

    bool isOnGround() const;
    void setOnGround(bool onGround);

    int getLives() const;
    void loseLife();
    bool isAlive() const;

    void respawn(sf::Vector2f spawnPosition);
    void reset(sf::Vector2f spawnPosition);

    void draw(sf::RenderTarget& target) const override;
};