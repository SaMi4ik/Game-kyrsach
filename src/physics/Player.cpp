#include "physics/Player.h"

// Конструктор персонажа
Player::Player(sf::Vector2f position, sf::Vector2f size)
    : GameObject(position, size) {
}

// Обновление положения персонажа и действие гравитации
void Player::update(float deltaTime) {
    velocity.y += 980.f * deltaTime;

    position.x += velocity.x * deltaTime;
    position.y += velocity.y * deltaTime;
}

// Горизонтальное перемещение
void Player::move(float direction) {
    velocity.x = direction * 250.f;
}

// Прыжок
void Player::jump() {
    if (onGround) {
        velocity.y = -500.f;
        onGround = false;
    }
}

// Получение скорости
sf::Vector2f Player::getVelocity() const {
    return velocity;
}

// Изменение скорости
void Player::setVelocity(sf::Vector2f velocity) {
    this->velocity = velocity;
}

// Проверка нахождения на поверхности
bool Player::isOnGround() const {
    return onGround;
}

// Изменение состояния персонажа
void Player::setOnGround(bool onGround) {
    this->onGround = onGround;
}

// Получение количества жизней
int Player::getLives() const {
    return lives;
}

// Потеря жизни
void Player::loseLife() {
    if (lives > 0) {
        lives--;
    }
}

// Проверка наличия жизней
bool Player::isAlive() const {
    return lives > 0;
}

// Возвращение персонажа в начало уровня
void Player::respawn(sf::Vector2f spawnPosition) {
    position = spawnPosition;
    velocity = {0.f, 0.f};
    onGround = false;
}

// Полный сброс состояния персонажа
void Player::reset(sf::Vector2f spawnPosition) {
    lives = Config::MAX_LIVES;
    respawn(spawnPosition);
}

// Установка типа персонажа
void Player::setCharacter(CharacterType type) {
    characterType = type;
}

// Получение типа персонажа
CharacterType Player::getCharacter() const {
    return characterType;
}

// Отрисовка персонажа
void Player::draw(sf::RenderTarget& target) const {
    sf::RectangleShape shape(size);
    shape.setPosition(position);

    switch (characterType) {
        case CharacterType::Biker:
            shape.setFillColor(sf::Color::Blue);
            break;

        case CharacterType::Punk:
            shape.setFillColor(sf::Color::Magenta);
            break;

        case CharacterType::Cyborg:
            shape.setFillColor(sf::Color::Cyan);
            break;
    }

    target.draw(shape);
}