
#include "math/MathTerminal.h"
#include "game/Level.h"
#include <SFML/Graphics.hpp>
#include <algorithm>

MathTerminal::MathTerminal(
    sf::Vector2f position,
    sf::Vector2f size
) : InteractiveObject(position, size) {
}

void MathTerminal::interact(Player& player, Level& level) {
    if (!level.isTaskSolved()) {
        level.openMathTask();
    }
}

bool MathTerminal::requiresInput() const {
    return true;
}

void MathTerminal::draw(sf::RenderTarget& target) const {

    // Загрузка текстуры терминала
    static sf::Texture texture;

    static const bool loaded = texture.loadFromFile(
        "assets/textures/objects/control-box-2.png"
    );

    if (loaded) {
        sf::Sprite sprite(texture);

        sf::Vector2u textureSize = texture.getSize();

        // Масштаб с сохранением пропорций
        float scale = std::min(
            size.x / textureSize.x,
            size.y / textureSize.y
        );

        sprite.setScale({scale, scale});

        // Расположение по центру хитбокса
        sprite.setPosition({
            position.x +
            (size.x - textureSize.x * scale) / 2.f,

            position.y +
            size.y - textureSize.y * scale
        });

        target.draw(sprite);
        return;
    }

    // Резервный вариант при отсутствии текстуры
    sf::RectangleShape shape(size);

    shape.setPosition(position);
    shape.setFillColor(sf::Color::Blue);
    shape.setOutlineColor(sf::Color::White);
    shape.setOutlineThickness(2.f);

    target.draw(shape);
}
