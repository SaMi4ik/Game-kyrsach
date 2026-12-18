#include "game/Menu.h"
#include "common/Config.h"

#include <stdexcept>

// Загрузка шрифта
Menu::Menu() {
    if (!font.openFromFile("assets/fonts/LiberationSans-Regular.ttf")) {
        throw std::runtime_error("Failed to load font");
    }
}

// Отрисовка текста
void Menu::drawText(
    sf::RenderTarget& target,
    const std::string& text,
    unsigned int size,
    float x,
    float y,
    sf::Color color
) const {
    sf::Text label(font, text, size);

    label.setPosition({x, y});
    label.setFillColor(color);

    target.draw(label);
}

// Отрисовка кнопки
void Menu::drawButton(
    sf::RenderTarget& target,
    const std::string& text,
    float x,
    float y
) const {
    sf::RectangleShape button({400.f, 65.f});

    button.setPosition({x, y});
    button.setFillColor(sf::Color(53, 71, 107));
    button.setOutlineColor(sf::Color(101, 125, 166));
    button.setOutlineThickness(2.f);

    target.draw(button);

    sf::Text label(font, text, 28);

    label.setFillColor(sf::Color::White);

    sf::FloatRect bounds = label.getLocalBounds();

    label.setOrigin({
        bounds.position.x + bounds.size.x / 2.f,
        bounds.position.y + bounds.size.y / 2.f
    });

    label.setPosition({
        x + 200.f,
        y + 32.5f
    });

    target.draw(label);
}

// Затемнение игрового экрана
void Menu::drawOverlay(sf::RenderTarget& target) const {
    sf::RectangleShape overlay({
        static_cast<float>(Config::WINDOW_WIDTH),
        static_cast<float>(Config::WINDOW_HEIGHT)
    });

    overlay.setFillColor(sf::Color(0, 0, 0, 180));

    target.draw(overlay);
}

// Главное меню
void Menu::drawMain(sf::RenderTarget& target) const {
    drawText(target, "MATH PLATFORMER", 52, 370.f, 90.f);

    drawText(
        target,
        "Educational adventure",
        24, 510.f, 165.f
    );

    drawButton(target, "1. Play", 440.f, 250.f);
    drawButton(target, "2. Rules", 440.f, 340.f);
    drawButton(target, "3. Exit", 440.f, 430.f);

    drawText(
        target,
        "Press 1, 2 or 3",
        20, 565.f, 600.f
    );
}

// Выбор сложности
void Menu::drawDifficulty(sf::RenderTarget& target) const {
    drawText(target, "SELECT DIFFICULTY", 48, 390.f, 100.f);

    drawButton(target, "1. Easy", 440.f, 250.f);
    drawButton(target, "2. Normal", 440.f, 340.f);
    drawButton(target, "3. Hard", 440.f, 430.f);

    drawText(
        target,
        "ESC - Back",
        22, 580.f, 600.f
    );
}

// Отрисовка экрана выбора персонажа
void Menu::drawCharacterSelection(sf::RenderTarget& target) const {
    drawText(target, "SELECT CHARACTER", 48, 390.f, 100.f);

    drawButton(target, "1. Biker", 440.f, 250.f);
    drawButton(target, "2. Punk", 440.f, 340.f);
    drawButton(target, "3. Cyborg", 440.f, 430.f);

    drawText(target, "ESC - Back", 20, 580.f, 600.f);
}

// Меню паузы
void Menu::drawPause(sf::RenderTarget& target) const {
    drawOverlay(target);

    drawText(target, "PAUSE", 52, 550.f, 100.f);

    drawButton(target, "1. Continue", 440.f, 250.f);
    drawButton(target, "2. Restart level", 440.f, 340.f);
    drawButton(target, "3. Main menu", 440.f, 430.f);

    drawText(
        target,
        "ESC - Continue",
        22, 555.f, 600.f
    );
}

// Правила игры
void Menu::drawRules(sf::RenderTarget& target) const {
    drawText(target, "GAME RULES", 48, 480.f, 50.f);

    drawText(target, "Controls:", 30, 120.f, 140.f);

    drawText(target, "A / D or arrows - Move", 24, 120.f, 190.f);
    drawText(target, "SPACE / W / UP - Jump", 24, 120.f, 230.f);
    drawText(target, "E - Interact", 24, 120.f, 270.f);
    drawText(target, "ESC - Pause", 24, 120.f, 310.f);

    drawText(target, "Level objectives:", 30, 650.f, 140.f);

    drawText(target, "Collect all coins - 1 star", 24, 650.f, 190.f);
    drawText(target, "Solve the math task - 1 star", 24, 650.f, 230.f);
    drawText(target, "Meet the time limit - 1 star", 24, 650.f, 270.f);

    drawText(
        target,
        "Levels 2-4 require at least 2 stars.",
        24, 120.f, 400.f
    );

    drawText(
        target,
        "The math task is mandatory on the final level.",
        24, 120.f, 440.f
    );

    drawText(
        target,
        "You have 3 lives on each level.",
        24, 120.f, 480.f
    );

    drawText(
        target,
        "ESC / ENTER - Back",
        22, 530.f, 620.f
    );
}

// Результаты прохождения уровня
void Menu::drawResults(
    sf::RenderTarget& target,
    int stars,
    bool passed
) const {
    if (passed) {
        drawText(
            target,
            "LEVEL COMPLETED",
            48, 400.f, 70.f,
            sf::Color(100, 220, 140)
        );
    }
    else {
        drawText(
            target,
            "LEVEL FAILED",
            48, 450.f, 70.f,
            sf::Color(230, 90, 90)
        );
    }

    drawText(
        target,
        "Stars: " + std::to_string(stars) + " / 3",
        40, 530.f, 170.f,
        sf::Color(255, 215, 0)
    );

    if (passed) {
        drawButton(target, "1. Continue", 440.f, 280.f);
    }

    drawButton(target, "2. Replay level", 440.f, 370.f);
    drawButton(target, "3. Main menu", 440.f, 460.f);
}

// Финальный экран победы
void Menu::drawVictory(sf::RenderTarget& target) const {
    drawText(
        target,
        "VICTORY!",
        72, 470.f, 150.f,
        sf::Color(255, 215, 0)
    );

    drawText(
        target,
        "You completed all levels!",
        32, 450.f, 300.f
    );

    drawText(
        target,
        "Congratulations!",
        28, 530.f, 370.f
    );

    drawButton(target, "ENTER - Main menu", 440.f, 480.f);
}