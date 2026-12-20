

#include "physics/Platform.h"
#include <algorithm>

// Отрисовка отдельного фрагмента текстуры
namespace {
    void drawTile(sf::RenderTarget& target,
                  const sf::Texture& texture,
                  sf::IntRect textureRect,
                  sf::Vector2f position,
                  sf::Vector2f size) {

        sf::Sprite sprite(texture, textureRect);

        sprite.setPosition(position);

        sprite.setScale({
            size.x / textureRect.size.x,
            size.y / textureRect.size.y
        });

        target.draw(sprite);
    }
}

// Конструктор платформы
Platform::Platform(sf::Vector2f position, sf::Vector2f size)
    : GameObject(position, size) {
}

// Отрисовка платформы
void Platform::draw(sf::RenderTarget& target) const {

    // Однократная загрузка текстуры
    static sf::Texture texture;

    static const bool loaded = texture.loadFromFile(
        "assets/textures/tiles/tileset.png"
    );

    // Если текстура не найдена
    if (!loaded) {
        sf::RectangleShape shape(size);
        shape.setPosition(position);
        shape.setFillColor(sf::Color(100, 100, 100));
        target.draw(shape);
        return;
    }

    // Высота верхней части платформы
    float topHeight = std::min(20.f, size.y);

    // Заполнение толстых платформ пола
    if (size.y > topHeight) {

        for (float y = topHeight; y < size.y; y += 20.f) {
            for (float x = 0.f; x < size.x; x += 20.f) {

                float width = std::min(20.f, size.x - x);
                float height = std::min(20.f, size.y - y);

                drawTile(
                    target,
                    texture,
                    sf::IntRect({160, 32}, {16, 16}),
                    {position.x + x, position.y + y},
                    {width, height}
                );
            }
        }
    }

    // Ширина боковых частей
    float edgeWidth = std::min(10.f, size.x / 2.f);

    // Левая часть платформы
    drawTile(
        target,
        texture,
        sf::IntRect({104, 176}, {8, 16}),
        position,
        {edgeWidth, topHeight}
    );

    // Средняя повторяющаяся часть
    for (float x = edgeWidth;
         x < size.x - edgeWidth;
         x += 40.f) {

        float width = std::min(
            40.f, size.x - edgeWidth - x
        );

        drawTile(
            target,
            texture,
            sf::IntRect({112, 176}, {32, 16}),
            {position.x + x, position.y},
            {width, topHeight}
        );
    }

    // Правая часть платформы
    drawTile(
        target,
        texture,
        sf::IntRect({144, 176}, {8, 16}),
        {position.x + size.x - edgeWidth, position.y},
        {edgeWidth, topHeight}
    );
}
