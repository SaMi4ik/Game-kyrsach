
#include "physics/Trap.h"
#include "game/Level.h"

// Конструктор ловушки
Trap::Trap(sf::Vector2f position, sf::Vector2f size)
    : InteractiveObject(position, size) {
}

// Взаимодействие с персонажем
void Trap::interact(Player& player, Level& level) {
    level.damagePlayer();
}

// Ловушка срабатывает автоматически
bool Trap::requiresInput() const {
    return false;
}

// Отрисовка шипов
void Trap::draw(sf::RenderTarget& target) const {
    int spikeCount = 3;
    float spikeWidth = size.x / spikeCount;

    for (int i = 0; i < spikeCount; i++) {
        sf::ConvexShape spike;

        spike.setPointCount(3);

        spike.setPoint(0, {0.f, size.y});
        spike.setPoint(1, {spikeWidth / 2.f, 0.f});
        spike.setPoint(2, {spikeWidth, size.y});

        spike.setPosition({
            position.x + i * spikeWidth,
            position.y
        });

        // Металлический цвет
        spike.setFillColor(sf::Color(45, 70, 85));

        // Красная неоновая окантовка
        spike.setOutlineColor(sf::Color(255, 40, 60));
        spike.setOutlineThickness(-1.5f);

        target.draw(spike);

        // Светлая сторона шипа
        sf::ConvexShape highlight;

        highlight.setPointCount(3);

        highlight.setPoint(0, {3.f, size.y - 3.f});
        highlight.setPoint(1, {
            spikeWidth / 2.f, 4.f
        });
        highlight.setPoint(2, {
            spikeWidth / 2.f, size.y - 3.f
        });

        highlight.setPosition({
            position.x + i * spikeWidth,
            position.y
        });

        highlight.setFillColor(sf::Color(95, 125, 140));

        target.draw(highlight);
    }

    // Металлическое основание
    sf::RectangleShape base({size.x, 4.f});

    base.setPosition({
        position.x,
        position.y + size.y - 4.f
    });

    base.setFillColor(sf::Color(25, 45, 60));
    target.draw(base);
}
