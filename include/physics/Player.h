
#pragma once

#include <array>
#include "physics/GameObject.h"
#include "common/Config.h"
#include "common/CharacterType.h"

class Player : public GameObject {
private:
    sf::Vector2f velocity{0.f, 0.f};
    int lives = Config::MAX_LIVES;
    bool onGround = false;

    CharacterType characterType = CharacterType::Biker;

    // Виды анимаций
    enum class Animation {
        Idle,
        Run,
        Jump
    };

    Animation currentAnimation = Animation::Idle;

    // Текстуры анимаций
    std::array<sf::Texture, 3> animationTextures;
    std::array<bool, 3> texturesLoaded{};

    float animationTime = 0.f;
    bool facingRight = true;

    static constexpr int FRAME_SIZE = 48;

    sf::Vector2f animationOrigin{16.f, 48.f};
    float visibleHeight = 32.f;

    void loadAnimations();
    void updateAnimation(float deltaTime);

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

    void setCharacter(CharacterType type);
    CharacterType getCharacter() const;

    void draw(sf::RenderTarget& target) const override;
};
