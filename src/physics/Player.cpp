
#include "physics/Player.h"
#include <algorithm>
#include <string>

// Конструктор персонажа
Player::Player(sf::Vector2f position, sf::Vector2f size)
    : GameObject(position, size) {

    loadAnimations();
}

// Загрузка текстур выбранного персонажа
void Player::loadAnimations() {
    std::string folder = "assets/textures/player/";

    switch (characterType) {
        case CharacterType::Biker:
            folder += "biker/";
            break;

        case CharacterType::Punk:
            folder += "punk/";
            break;

        case CharacterType::Cyborg:
            folder += "cyborg/";
            break;
    }

    std::string fileNames[] = {
        "idle.png",
        "run.png",
        "jump.png"
    };

    // Загрузка трёх анимаций
    for (int i = 0; i < 3; i++) {
        texturesLoaded[i] =
            animationTextures[i].loadFromFile(
                folder + fileNames[i]
            );

        if (texturesLoaded[i]) {
            sf::Vector2u dimensions =
                animationTextures[i].getSize();

            texturesLoaded[i] =
                dimensions.y == FRAME_SIZE &&
                dimensions.x >= FRAME_SIZE &&
                dimensions.x % FRAME_SIZE == 0;

            animationTextures[i].setSmooth(false);
        }
    }

    // Начальные параметры расположения спрайта
    animationOrigin = {16.f, 48.f};
    visibleHeight = 32.f;

    // Определение видимых границ персонажа
    // без учёта прозрачной области
    if (texturesLoaded[0]) {
        sf::Image image =
            animationTextures[0].copyToImage();

        int minX = FRAME_SIZE;
        int minY = FRAME_SIZE;
        int maxX = -1;
        int maxY = -1;

        for (int y = 0; y < FRAME_SIZE; y++) {
            for (int x = 0; x < FRAME_SIZE; x++) {

                sf::Color pixel = image.getPixel({
                    static_cast<unsigned int>(x),
                    static_cast<unsigned int>(y)
                });

                if (pixel.a > 0) {
                    minX = std::min(minX, x);
                    minY = std::min(minY, y);
                    maxX = std::max(maxX, x);
                    maxY = std::max(maxY, y);
                }
            }
        }

        if (maxX >= minX && maxY >= minY) {
            animationOrigin = {
                (minX + maxX + 1) / 2.f,
                static_cast<float>(maxY + 1)
            };

            visibleHeight =
                static_cast<float>(maxY - minY + 1);
        }
    }

    currentAnimation = Animation::Idle;
    animationTime = 0.f;
}

// Обновление анимации
void Player::updateAnimation(float deltaTime) {
    Animation newAnimation;

    if (!onGround) {
        newAnimation = Animation::Jump;
    }
    else if (velocity.x != 0.f) {
        newAnimation = Animation::Run;
    }
    else {
        newAnimation = Animation::Idle;
    }

    // При смене анимации начинаем с первого кадра
    if (newAnimation != currentAnimation) {
        currentAnimation = newAnimation;
        animationTime = 0.f;
    }
    else {
        animationTime += deltaTime;
    }
}

// Обновление положения персонажа и гравитация
void Player::update(float deltaTime) {
    velocity.y += 980.f * deltaTime;

    position.x += velocity.x * deltaTime;
    position.y += velocity.y * deltaTime;

    updateAnimation(deltaTime);
}

// Горизонтальное перемещение
void Player::move(float direction) {
    velocity.x = direction * 250.f;

    // Изменение направления взгляда
    if (direction > 0.f) {
        facingRight = true;
    }
    else if (direction < 0.f) {
        facingRight = false;
    }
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

    facingRight = true;
    currentAnimation = Animation::Idle;
    animationTime = 0.f;
}

// Полный сброс состояния персонажа
void Player::reset(sf::Vector2f spawnPosition) {
    lives = Config::MAX_LIVES;
    respawn(spawnPosition);
}

// Установка типа персонажа
void Player::setCharacter(CharacterType type) {
    if (characterType != type) {
        characterType = type;
        loadAnimations();
    }
}

// Получение типа персонажа
CharacterType Player::getCharacter() const {
    return characterType;
}

// Отрисовка персонажа
void Player::draw(sf::RenderTarget& target) const {

    int index = static_cast<int>(currentAnimation);

    // Если текстура успешно загружена
    if (texturesLoaded[index]) {

        const sf::Texture& texture =
            animationTextures[index];

        int frameCount =
            texture.getSize().x / FRAME_SIZE;

        // Длительность одного кадра
        float frameDuration = 0.12f;

        if (currentAnimation == Animation::Idle) {
            frameDuration = 0.18f;
        }

        int frame = static_cast<int>(
            animationTime / frameDuration
        );

        // Прыжок проигрывается один раз
        if (currentAnimation == Animation::Jump) {
            frame = std::min(frame, frameCount - 1);
        }
        else {
            // Бег и стояние повторяются
            frame = frame % frameCount;
        }

        // Выбираем нужный кадр изображения
        sf::Sprite sprite(
            texture,
            sf::IntRect(
                {frame * FRAME_SIZE, 0},
                {FRAME_SIZE, FRAME_SIZE}
            )
        );

        // Масштаб относительно высоты персонажа
        float scale = size.y / visibleHeight;

        sprite.setOrigin(animationOrigin);

        // Поворот персонажа в нужную сторону
        sprite.setScale({
            facingRight ? scale : -scale,
            scale
        });

        // Совмещение ног персонажа с хитбоксом
        sprite.setPosition({
            position.x + size.x / 2.f,
            position.y + size.y
        });

        target.draw(sprite);
        return;
    }

    // Если текстура отсутствует,
    // рисуем обычный прямоугольник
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
