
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

        spike.setFillColor(sf::Color::Red);

        target.draw(spike);
    }
}
