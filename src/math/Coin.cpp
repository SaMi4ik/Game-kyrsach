
#include "math/Coin.h"
#include "game/Level.h"
#include <SFML/Graphics.hpp>

// Конструктор
Coin::Coin(sf::Vector2f position, sf::Vector2f size)
    : InteractiveObject(position, size) {
}

// Проверка, собран ли кристалл
bool Coin::isCollected() const {
    return collected;
}

// Сброс состояния
void Coin::reset() {
    collected = false;
}

// Взаимодействие с персонажем
void Coin::interact(Player& player, Level& level) {
    if (!collected) {
        collected = true;
        level.collectCoin();
    }
}

// Автоматическое взаимодействие
bool Coin::requiresInput() const {
    return false;
}

// Отрисовка кристалла
void Coin::draw(sf::RenderTarget& target) const {

    // Собранный кристалл не отображается
    if (collected) {
        return;
    }

    // Однократная загрузка текстуры
    static sf::Texture texture;

    static const bool loaded = texture.loadFromFile(
        "assets/textures/objects/crystal.png"
    );

    // Таймер анимации
    static sf::Clock animationClock;

    if (loaded) {

        constexpr int FRAME_SIZE = 16;

        sf::Vector2u textureSize = texture.getSize();

        int frameCount = textureSize.x / FRAME_SIZE;

        if (textureSize.y == FRAME_SIZE &&
            textureSize.x % FRAME_SIZE == 0 &&
            frameCount > 0) {

            // Время одного кадра
            float frameDuration = 0.15f;

            // Определение текущего кадра
            float time =
                animationClock.getElapsedTime().asSeconds();

            int frame = static_cast<int>(
                time / frameDuration
            ) % frameCount;

            // Вырезание текущего кадра
            sf::Sprite sprite(
                texture,
                sf::IntRect(
                    {frame * FRAME_SIZE, 0},
                    {FRAME_SIZE, FRAME_SIZE}
                )
            );

            // Установка положения
            sprite.setPosition(position);

            // Масштабирование под размер объекта
            sprite.setScale({
                size.x / FRAME_SIZE,
                size.y / FRAME_SIZE
            });

            target.draw(sprite);
            return;
        }
    }

    // Резервный вариант при отсутствии текстуры
    sf::CircleShape shape(1.f);

    shape.setScale({
        size.x / 2.f,
        size.y / 2.f
    });

    shape.setPosition(position);
    shape.setFillColor(sf::Color::Yellow);

    target.draw(shape);
}
