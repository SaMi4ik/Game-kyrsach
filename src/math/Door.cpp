
#include "math/Door.h"
#include "game/Level.h"
#include <SFML/Graphics.hpp>

Door::Door(sf::Vector2f position, sf::Vector2f size)
    : InteractiveObject(position, size) {
}

void Door::interact(Player& player, Level& level) {
    level.tryFinish();
}

bool Door::requiresInput() const {
    return true;
}

void Door::draw(sf::RenderTarget& target) const {

    // Загрузка тайлсета
    static sf::Texture texture;

    static const bool loaded = texture.loadFromFile(
        "assets/textures/tiles/tileset.png"
    );

    if (loaded) {

        // Вырезаем изображение портала
        sf::Sprite sprite(
            texture,
            sf::IntRect({232, 176}, {32, 64})
        );

        sprite.setPosition(position);

        sprite.setScale({
            size.x / 32.f,
            size.y / 64.f
        });

        target.draw(sprite);

        // Указатель выхода
        static sf::Texture arrowTexture;

        static const bool arrowLoaded =
            arrowTexture.loadFromFile(
                "assets/textures/objects/banner-arrow.png"
            );

        if (arrowLoaded) {
            sf::Sprite arrow(arrowTexture);

            sf::Vector2u arrowSize =
                arrowTexture.getSize();

            float scale = 30.f / arrowSize.y;

            arrow.setScale({scale, scale});

            arrow.setPosition({
                position.x + size.x * 0.75f,
                position.y - 35.f
            });

            target.draw(arrow);
        }

        return;
    }

    // Резервная отрисовка
    sf::RectangleShape shape(size);

    shape.setPosition(position);
    shape.setFillColor(sf::Color::Green);
    shape.setOutlineColor(sf::Color::White);
    shape.setOutlineThickness(2.f);

    target.draw(shape);
}
