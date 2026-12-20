
#include "game/Menu.h"
#include "common/Config.h"

#include <stdexcept>
#include <algorithm>

// Цвета интерфейса
namespace {
    const sf::Color Neon(100, 225, 240);
    const sf::Color Gold(255, 215, 70);
    const sf::Color LightText(220, 235, 245);

    // Отрисовка текстуры заданного размера
    void drawTexture(
        sf::RenderTarget& target,
        const sf::Texture& texture,
        float x,
        float y,
        float width,
        float height
    ) {
        sf::Sprite sprite(texture);

        sf::Vector2u size = texture.getSize();

        sprite.setPosition({x, y});

        sprite.setScale({
            width / size.x,
            height / size.y
        });

        target.draw(sprite);
    }
}

// Конструктор меню
Menu::Menu() {
    if (!font.openFromFile(
        "assets/fonts/LiberationSans-Regular.ttf"
    )) {
        throw std::runtime_error("Failed to load font");
    }

    loadTextures();
}

// Загрузка графических ресурсов
void Menu::loadTextures() {

    std::string backgroundPaths[] = {
        "assets/textures/backgrounds/city1/far-buildings.png",
        "assets/textures/backgrounds/city1/back-buildings.png",
        "assets/textures/backgrounds/city1/foreground.png"
    };

    backgroundLoaded = true;

    for (int i = 0; i < 3; i++) {
        if (!backgroundTextures[i].loadFromFile(
            backgroundPaths[i]
        )) {
            backgroundLoaded = false;
        }

        backgroundTextures[i].setSmooth(false);
    }

    std::string buttonPaths[] = {
        "Button_05.png",
        "Button_06.png",
        "Button_08.png"
    };

    buttonsLoaded = true;

    for (int i = 0; i < 3; i++) {
        if (!buttonTextures[i].loadFromFile(
            "assets/textures/ui/buttons/" + buttonPaths[i]
        )) {
            buttonsLoaded = false;
        }

        buttonTextures[i].setSmooth(false);
    }

    std::string framePaths[] = {
        "Frame_46.png",
        "Frame_47.png",
        "Frame_48.png",
        "Frame_55.png",
        "Frame_56.png",
        "Frame_57.png",
        "Frame_64.png",
        "Frame_65.png",
        "Frame_66.png"
    };

    framesLoaded = true;

    for (int i = 0; i < 9; i++) {
        if (!frameTextures[i].loadFromFile(
            "assets/textures/ui/frames/" + framePaths[i]
        )) {
            framesLoaded = false;
        }

        frameTextures[i].setSmooth(false);
    }

    std::string characterPaths[] = {
        "biker/idle.png",
        "punk/idle.png",
        "cyborg/idle.png"
    };

    for (int i = 0; i < 3; i++) {
        characterLoaded[i] =
            characterTextures[i].loadFromFile(
                "assets/textures/player/" +
                characterPaths[i]
            );

        if (characterLoaded[i]) {
            sf::Vector2u size =
                characterTextures[i].getSize();

            characterLoaded[i] =
                size.x >= 48 && size.y >= 48;

            characterTextures[i].setSmooth(false);
        }
    }
}

// Отрисовка фона меню
void Menu::drawBackground(
    sf::RenderTarget& target
) const {

    sf::RectangleShape background({
        static_cast<float>(Config::WINDOW_WIDTH),
        static_cast<float>(Config::WINDOW_HEIGHT)
    });

    background.setFillColor(sf::Color(15, 23, 38));
    target.draw(background);

    if (backgroundLoaded) {
        for (const auto& texture : backgroundTextures) {
            sf::Sprite sprite(texture);

            sf::Vector2u size = texture.getSize();

            float scale =
                static_cast<float>(Config::WINDOW_WIDTH)
                / size.x;

            sprite.setScale({scale, scale});

            sprite.setPosition({
                0.f,
                Config::WINDOW_HEIGHT - size.y * scale
            });

            target.draw(sprite);
        }
    }

    drawOverlay(target);
}

// Отрисовка обычного текста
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

// Отрисовка текста по центру
void Menu::drawCenteredText(
    sf::RenderTarget& target,
    const std::string& text,
    unsigned int size,
    float x,
    float y,
    sf::Color color
) const {
    sf::Text label(font, text, size);

    sf::FloatRect bounds = label.getLocalBounds();

    label.setOrigin({
        bounds.position.x + bounds.size.x / 2.f,
        bounds.position.y + bounds.size.y / 2.f
    });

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
    float width = 400.f;
    float height = 65.f;
    float edge = 65.f;

    if (buttonsLoaded) {

        // Левая часть
        drawTexture(
            target, buttonTextures[0],
            x, y,
            edge, height
        );

        // Средняя часть
        drawTexture(
            target, buttonTextures[1],
            x + edge, y,
            width - edge * 2.f, height
        );

        // Правая часть
        drawTexture(
            target, buttonTextures[2],
            x + width - edge, y,
            edge, height
        );
    }
    else {
        // Резервный вариант кнопки
        sf::RectangleShape button({width, height});

        button.setPosition({x, y});
        button.setFillColor(sf::Color(55, 20, 65));
        button.setOutlineColor(Neon);
        button.setOutlineThickness(2.f);

        target.draw(button);
    }

    drawCenteredText(
        target,
        text,
        28,
        x + width / 2.f,
        y + height / 2.f,
        LightText
    );
}

// Отрисовка информационной панели
void Menu::drawPanel(
    sf::RenderTarget& target,
    float x,
    float y,
    float width,
    float height
) const {
    if (!framesLoaded) {
        sf::RectangleShape panel({width, height});

        panel.setPosition({x, y});
        panel.setFillColor(sf::Color(20, 30, 50, 240));
        panel.setOutlineColor(Neon);
        panel.setOutlineThickness(2.f);

        target.draw(panel);
        return;
    }

    float border = std::min({
        32.f,
        width / 2.f,
        height / 2.f
    });

    float widths[] = {
        border,
        width - 2.f * border,
        border
    };

    float heights[] = {
        border,
        height - 2.f * border,
        border
    };

    float positionsX[] = {
        x,
        x + border,
        x + width - border
    };

    float positionsY[] = {
        y,
        y + border,
        y + height - border
    };

    // Сборка панели из девяти частей
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {

            int index = row * 3 + col;

            drawTexture(
                target,
                frameTextures[index],
                positionsX[col],
                positionsY[row],
                widths[col],
                heights[row]
            );
        }
    }
}

// Изображение персонажа в меню выбора
void Menu::drawCharacter(
    sf::RenderTarget& target,
    int index,
    float x,
    float y
) const {
    if (characterLoaded[index]) {

        sf::Sprite sprite(
            characterTextures[index],
            sf::IntRect({0, 0}, {48, 48})
        );

        sprite.setOrigin({16.f, 48.f});
        sprite.setScale({4.f, 4.f});
        sprite.setPosition({x, y});

        target.draw(sprite);
    }
    else {
        sf::RectangleShape shape({60.f, 100.f});

        sf::Color colors[] = {
            sf::Color::Blue,
            sf::Color::Magenta,
            sf::Color::Cyan
        };

        shape.setFillColor(colors[index]);
        shape.setPosition({x - 30.f, y - 100.f});

        target.draw(shape);
    }
}

// Затемнение экрана
void Menu::drawOverlay(
    sf::RenderTarget& target
) const {
    sf::RectangleShape overlay({
        static_cast<float>(Config::WINDOW_WIDTH),
        static_cast<float>(Config::WINDOW_HEIGHT)
    });

    overlay.setFillColor(sf::Color(0, 0, 0, 180));

    target.draw(overlay);
}

// Главное меню
void Menu::drawMain(
    sf::RenderTarget& target
) const {
    drawBackground(target);

    drawPanel(target, 330.f, 55.f, 620.f, 610.f);

    drawCenteredText(
        target, "MATH PLATFORMER",
        52, 640.f, 125.f, Neon
    );

    drawCenteredText(
        target, "Educational adventure",
        24, 640.f, 185.f, LightText
    );

    drawButton(target, "1. Play", 440.f, 250.f);
    drawButton(target, "2. Rules", 440.f, 340.f);
    drawButton(target, "3. Exit", 440.f, 430.f);

    drawCenteredText(
        target, "Press 1, 2 or 3",
        20, 640.f, 610.f, Neon
    );
}

// Выбор сложности
void Menu::drawDifficulty(
    sf::RenderTarget& target
) const {
    drawBackground(target);

    drawPanel(target, 330.f, 55.f, 620.f, 610.f);

    drawCenteredText(
        target, "SELECT DIFFICULTY",
        48, 640.f, 135.f, Neon
    );

    drawButton(target, "1. Easy", 440.f, 250.f);
    drawButton(target, "2. Normal", 440.f, 340.f);
    drawButton(target, "3. Hard", 440.f, 430.f);

    drawCenteredText(
        target, "ESC - Back",
        22, 640.f, 610.f, LightText
    );
}

// Выбор персонажа
void Menu::drawCharacterSelection(
    sf::RenderTarget& target
) const {
    drawBackground(target);

    drawCenteredText(
        target, "SELECT CHARACTER",
        52, 640.f, 110.f, Neon
    );

    std::string names[] = {
        "1. Biker",
        "2. Punk",
        "3. Cyborg"
    };

    for (int i = 0; i < 3; i++) {

        float x = 170.f + i * 320.f;

        // Карточка персонажа
        drawPanel(
            target, x, 190.f, 300.f, 360.f
        );

        // Изображение персонажа
        drawCharacter(
            target, i, x + 150.f, 420.f
        );

        // Имя персонажа
        drawCenteredText(
            target, names[i],
            30, x + 150.f, 485.f, Neon
        );
    }

    drawCenteredText(
        target, "Press 1, 2 or 3 to select",
        24, 640.f, 605.f, LightText
    );

    drawCenteredText(
        target, "ESC - Back",
        20, 640.f, 650.f, LightText
    );
}

// Меню паузы
void Menu::drawPause(
    sf::RenderTarget& target
) const {
    drawOverlay(target);

    drawPanel(target, 330.f, 55.f, 620.f, 610.f);

    drawCenteredText(
        target, "PAUSE",
        52, 640.f, 135.f, Neon
    );

    drawButton(target, "1. Continue", 440.f, 250.f);
    drawButton(target, "2. Restart level", 440.f, 340.f);
    drawButton(target, "3. Main menu", 440.f, 430.f);

    drawCenteredText(
        target, "ESC - Continue",
        22, 640.f, 610.f, LightText
    );
}

// Правила игры
void Menu::drawRules(
    sf::RenderTarget& target
) const {
    drawBackground(target);

    drawPanel(target, 65.f, 25.f, 1150.f, 670.f);

    drawCenteredText(
        target, "GAME RULES",
        48, 640.f, 85.f, Neon
    );

    drawText(target, "Controls:",
        30, 120.f, 140.f, Neon);

    drawText(target, "A / D or arrows - Move",
        24, 120.f, 190.f);

    drawText(target, "SPACE / W / UP - Jump",
        24, 120.f, 230.f);

    drawText(target, "E - Interact",
        24, 120.f, 270.f);

    drawText(target, "ESC - Pause",
        24, 120.f, 310.f);

    drawText(target, "Level objectives:",
        30, 650.f, 140.f, Gold);

    drawText(target, "Collect all crystals - 1 star",
        24, 650.f, 190.f);

    drawText(target, "Solve the math task - 1 star",
        24, 650.f, 230.f);

    drawText(target, "Meet the time limit - 1 star",
        24, 650.f, 270.f);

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

    drawCenteredText(
        target, "ESC / ENTER - Back",
        22, 640.f, 635.f, Neon
    );
}

// Результаты прохождения
void Menu::drawResults(
    sf::RenderTarget& target,
    int stars,
    bool passed
) const {
    drawBackground(target);

    drawPanel(target, 330.f, 35.f, 620.f, 650.f);

    if (passed) {
        drawCenteredText(
            target, "LEVEL COMPLETED",
            48, 640.f, 105.f,
            sf::Color(100, 235, 150)
        );
    }
    else {
        drawCenteredText(
            target, "LEVEL FAILED",
            48, 640.f, 105.f,
            sf::Color(255, 85, 100)
        );
    }

    drawCenteredText(
        target,
        "Stars: " + std::to_string(stars) + " / 3",
        40, 640.f, 205.f, Gold
    );

    if (passed) {
        drawButton(
            target, "1. Continue", 440.f, 280.f
        );
    }

    drawButton(
        target, "2. Replay level", 440.f, 370.f
    );

    drawButton(
        target, "3. Main menu", 440.f, 460.f
    );
}

// Финальный экран победы
void Menu::drawVictory(
    sf::RenderTarget& target
) const {
    drawBackground(target);

    drawPanel(target, 330.f, 75.f, 620.f, 570.f);

    drawCenteredText(
        target, "VICTORY!",
        72, 640.f, 190.f, Gold
    );

    drawCenteredText(
        target, "You completed all levels!",
        32, 640.f, 300.f, Neon
    );

    drawCenteredText(
        target, "Congratulations!",
        28, 640.f, 370.f, LightText
    );

    drawButton(
        target, "ENTER - Main menu",
        440.f, 480.f
    );
}
