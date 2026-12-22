
#include "game/HUD.h"
#include "common/Config.h"

#include <stdexcept>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <array>

namespace {

    // Цвета интерфейса
    const sf::Color Neon(100, 225, 240);
    const sf::Color Gold(255, 215, 70);
    const sf::Color Red(255, 75, 100);
    const sf::Color Green(100, 235, 150);
    const sf::Color Inactive(65, 80, 100);

    // Текстуры интерфейса
    struct HUDTextures {
        std::array<sf::Texture, 9> frames;
        std::array<sf::Texture, 3> buttons;

        std::array<sf::Texture, 8> healthBars;
        std::array<sf::Texture, 8> energyBars;

        sf::Texture star;
        sf::Texture check;
        sf::Texture pause;
        sf::Texture crystal;

        bool framesLoaded = true;
        bool buttonsLoaded = true;
        bool healthLoaded = true;
        bool energyLoaded = true;

        bool starLoaded = false;
        bool checkLoaded = false;
        bool pauseLoaded = false;
        bool crystalLoaded = false;

        HUDTextures() {

            // Загрузка рамок
            std::string frameNames[] = {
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

            for (int i = 0; i < 9; i++) {
                if (!frames[i].loadFromFile(
                    "assets/textures/ui/frames/" +
                    frameNames[i]
                )) {
                    framesLoaded = false;
                }

                frames[i].setSmooth(false);
            }

            // Загрузка кнопок
            std::string buttonNames[] = {
                "Button_05.png",
                "Button_06.png",
                "Button_08.png"
            };

            for (int i = 0; i < 3; i++) {
                if (!buttons[i].loadFromFile(
                    "assets/textures/ui/buttons/" +
                    buttonNames[i]
                )) {
                    buttonsLoaded = false;
                }

                buttons[i].setSmooth(false);
            }

            // Загрузка полос здоровья и времени
            for (int i = 0; i < 8; i++) {

                std::string number =
                    std::to_string(i + 1);

                if (!healthBars[i].loadFromFile(
                    "assets/textures/ui/bars/HealthBar" +
                    number + ".png"
                )) {
                    healthLoaded = false;
                }

                if (!energyBars[i].loadFromFile(
                    "assets/textures/ui/bars/EnergyBar" +
                    number + ".png"
                )) {
                    energyLoaded = false;
                }

                healthBars[i].setSmooth(false);
                energyBars[i].setSmooth(false);
            }

            // Загрузка иконок
            starLoaded = star.loadFromFile(
                "assets/textures/ui/icons/Icon_09.png"
            );

            checkLoaded = check.loadFromFile(
                "assets/textures/ui/icons/Icon_10.png"
            );

            pauseLoaded = pause.loadFromFile(
                "assets/textures/ui/icons/Icon_23.png"
            );

            crystalLoaded = crystal.loadFromFile(
                "assets/textures/objects/crystal.png"
            );

            if (crystalLoaded) {
                sf::Vector2u size = crystal.getSize();

                crystalLoaded =
                    size.x >= 16 && size.y >= 16;
            }
        }
    };

    // Однократная загрузка ресурсов
    const HUDTextures& getTextures() {
        static HUDTextures textures;
        return textures;
    }

    // Отрисовка прямоугольника
    void drawRectangle(
        sf::RenderTarget& target,
        float x,
        float y,
        float width,
        float height,
        sf::Color color
    ) {
        sf::RectangleShape shape({width, height});

        shape.setPosition({x, y});
        shape.setFillColor(color);

        target.draw(shape);
    }

    // Отрисовка текстуры
    void drawTexture(
        sf::RenderTarget& target,
        const sf::Texture& texture,
        float x,
        float y,
        float width,
        float height,
        sf::Color color = sf::Color::White
    ) {
        sf::Sprite sprite(texture);

        sf::Vector2u size = texture.getSize();

        sprite.setPosition({x, y});

        sprite.setScale({
            width / size.x,
            height / size.y
        });

        sprite.setColor(color);

        target.draw(sprite);
    }

    // Отрисовка текста по центру
    void drawCenteredText(
        sf::RenderTarget& target,
        const sf::Font& font,
        const std::string& text,
        unsigned int size,
        float x,
        float y,
        sf::Color color,
        float maxWidth = 0.f
    ) {
        sf::Text label(font, sf::String::fromUtf8(text.begin(), text.end()), size);

        // Масштабирование длинного текста
        while (maxWidth > 0.f &&
               label.getLocalBounds().size.x > maxWidth &&
               size > 16) {

            size--;
            label.setCharacterSize(size);
        }

        sf::FloatRect bounds = label.getLocalBounds();

        label.setOrigin({
            bounds.position.x + bounds.size.x / 2.f,
            bounds.position.y + bounds.size.y / 2.f
        });

        label.setPosition({x, y});
        label.setFillColor(color);

        target.draw(label);
    }

    // Отрисовка полосы здоровья или времени
    void drawBar(
        sf::RenderTarget& target,
        const std::array<sf::Texture, 8>& textures,
        bool loaded,
        float x,
        float y,
        float width,
        float height,
        float fraction,
        sf::Color fallbackColor
    ) {
        fraction = std::clamp(
            fraction, 0.f, 1.f
        );

        // Резервный вариант
        if (!loaded) {
            drawRectangle(
                target,
                x, y, width, height,
                Inactive
            );

            drawRectangle(
                target,
                x, y, width * fraction, height,
                fallbackColor
            );

            return;
        }

        float partWidth = width / 4.f;

        // Полоса состоит из четырёх частей
        for (int i = 0; i < 4; i++) {

            float partX = x + i * partWidth;

            // Пустая часть полосы
            drawTexture(
                target,
                textures[i + 4],
                partX, y,
                partWidth, height
            );

            // Степень заполнения текущей части
            float filled = std::clamp(
                fraction * 4.f - i,
                0.f, 1.f
            );

            if (filled > 0.f) {

                const sf::Texture& texture =
                    textures[i];

                sf::Vector2u size =
                    texture.getSize();

                int visibleWidth =
                    static_cast<int>(
                        size.x * filled
                    );

                if (visibleWidth > 0) {

                    sf::Sprite sprite(
                        texture,
                        sf::IntRect(
                            {0, 0},
                            {
                                visibleWidth,
                                static_cast<int>(size.y)
                            }
                        )
                    );

                    sprite.setPosition({partX, y});

                    sprite.setScale({
                        partWidth / size.x,
                        height / size.y
                    });

                    target.draw(sprite);
                }
            }
        }
    }

    // Отрисовка иконки кристалла
    void drawCrystal(
        sf::RenderTarget& target,
        float x,
        float y
    ) {
        const auto& textures = getTextures();

        if (textures.crystalLoaded) {
            sf::Sprite sprite(
                textures.crystal,
                sf::IntRect({0, 0}, {16, 16})
            );

            sprite.setPosition({x, y});
            sprite.setScale({2.f, 2.f});

            target.draw(sprite);
        }
        else {
            sf::CircleShape shape(12.f, 4);

            shape.setPosition({x, y});
            shape.setFillColor(Gold);

            target.draw(shape);
        }
    }

    // Отрисовка металлической рамки
    void drawPanel(
        sf::RenderTarget& target,
        float x,
        float y,
        float width,
        float height
    ) {
        const auto& textures = getTextures();

        if (!textures.framesLoaded) {
            drawRectangle(
                target,
                x, y, width, height,
                sf::Color(30, 45, 70)
            );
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

        for (int row = 0; row < 3; row++) {
            for (int col = 0; col < 3; col++) {

                int index = row * 3 + col;

                drawTexture(
                    target,
                    textures.frames[index],
                    positionsX[col],
                    positionsY[row],
                    widths[col],
                    heights[row]
                );
            }
        }
    }

    // Отрисовка кнопки ответа
    void drawAnswerButton(
        sf::RenderTarget& target,
        float x,
        float y
    ) {
        const auto& textures = getTextures();

        float width = 330.f;
        float height = 65.f;
        float edge = 65.f;

        if (textures.buttonsLoaded) {

            drawTexture(
                target,
                textures.buttons[0],
                x, y, edge, height
            );

            drawTexture(
                target,
                textures.buttons[1],
                x + edge, y,
                width - edge * 2.f, height
            );

            drawTexture(
                target,
                textures.buttons[2],
                x + width - edge, y,
                edge, height
            );
        }
        else {
            drawRectangle(
                target,
                x, y, width, height,
                sf::Color(65, 25, 75)
            );
        }
    }
}

// Загрузка шрифта
HUD::HUD() {
    if (!font.openFromFile(
        "assets/fonts/LiberationSans-Regular.ttf"
    )) {
        throw std::runtime_error(
            "Failed to load HUD font"
        );
    }
}

// Отрисовка текста
void HUD::drawText(
    sf::RenderTarget& target,
    const std::string& text,
    unsigned int size,
    float x,
    float y,
    sf::Color color
) const {
    sf::Text label(font, sf::String::fromUtf8(text.begin(), text.end()), size);

    label.setPosition({x, y});
    label.setFillColor(color);

    target.draw(label);
}

// Отрисовка игрового интерфейса
void HUD::draw(
    sf::RenderTarget& target,
    const Level& level
) const {
    const auto& textures = getTextures();

    // Основная панель
    drawRectangle(
        target,
        0.f, 0.f,
        static_cast<float>(Config::WINDOW_WIDTH),
        95.f,
        sf::Color(12, 20, 35, 245)
    );

    // Неоновая граница
    drawRectangle(
        target,
        0.f, 93.f,
        static_cast<float>(Config::WINDOW_WIDTH),
        2.f,
        Neon
    );

    // Разделители показателей
    float separators[] = {
        255.f, 515.f, 790.f, 1040.f
    };

    for (float x : separators) {
        drawRectangle(
            target,
            x, 12.f, 1.f, 70.f,
            sf::Color(45, 80, 100)
        );
    }

    // Номер уровня
    drawText(
        target,
        u8"Уровень: " +
        std::to_string(level.getLevelNumber()) +
        " / " +
        std::to_string(Config::LEVEL_COUNT),
        24, 25.f, 10.f, Neon
    );

    // Статус математической задачи
    drawText(
        target,
        level.isTaskSolved()
            ? u8"Задачи: решены"
            : u8"Задачи: не решены",
        20, 25.f, 52.f,
        level.isTaskSolved()
            ? Green
            : sf::Color::White
    );

    // Галочка решённой задачи
    if (level.isTaskSolved() &&
        textures.checkLoaded) {

        drawTexture(
            target,
            textures.check,
            195.f, 50.f,
            24.f, 24.f,
            Green
        );
    }

    // Количество жизней
    drawText(
        target,
        u8"Жизни: " +
        std::to_string(level.getLives()) +
        " / " +
        std::to_string(Config::MAX_LIVES),
        24, 280.f, 10.f, Red
    );

    // Полоса здоровья
    float health =
        static_cast<float>(level.getLives()) /
        Config::MAX_LIVES;

    drawBar(
        target,
        textures.healthBars,
        textures.healthLoaded,
        280.f, 52.f,
        210.f, 25.f,
        health,
        Red
    );

    // Иконка кристалла
    drawCrystal(target, 530.f, 5.f);

    // Количество кристаллов
    drawText(
        target,
        u8"Кристаллы: " +
        std::to_string(level.getCollectedCoins()) +
        " / " +
        std::to_string(level.getTotalCoins()),
        20, 565.f, 10.f,
        Gold
    );

    // Количество звёзд
    drawText(
        target,
        u8"Звёзды: " +
        std::to_string(level.getStars()) +
        " / 3",
        19, 535.f, 52.f, Gold
    );

    // Графическое отображение звёзд
    if (textures.starLoaded) {
        for (int i = 0; i < 3; i++) {

            drawTexture(
                target,
                textures.star,
                660.f + i * 30.f,
                50.f,
                26.f, 26.f,
                i < level.getStars()
                    ? Gold
                    : Inactive
            );
        }
    }

    // Игровое время
    float elapsedTime = level.getElapsedTime();
    float timeLimit = level.getTimeLimit();

    std::ostringstream timeText;

    timeText << std::fixed
             << std::setprecision(1)
             << elapsedTime;

    drawText(
        target,
        u8"Время: " +
        timeText.str() +
        " / " +
        std::to_string(
            static_cast<int>(timeLimit)
        ) +
        u8" с",
        20, 805.f, 10.f,
        elapsedTime > timeLimit
            ? Red
            : sf::Color::White
    );

    // Доля оставшегося времени
    float remaining = 0.f;

    if (timeLimit > 0.f) {
        remaining = std::clamp(
            1.f - elapsedTime / timeLimit,
            0.f, 1.f
        );
    }

    // Полоса оставшегося времени
    drawBar(
        target,
        textures.energyBars,
        textures.energyLoaded,
        805.f, 52.f,
        210.f, 25.f,
        remaining,
        Neon
    );

    // Иконка паузы
    if (textures.pauseLoaded) {
        drawTexture(
            target,
            textures.pause,
            1060.f, 32.f,
            25.f, 25.f,
            Neon
        );
    }

    drawText(
        target,
        u8"ESC — Пауза",
        21, 1100.f, 30.f,
        Neon
    );

    // Математическое задание
    if (level.isDoorMessageVisible()) {
    drawRectangle(
        target,
        290.f, 205.f,
        700.f, 65.f,
        sf::Color(90, 20, 35, 230)
    );

    sf::Text message(
        font,
        L"Сначала решите все математические задачи!",
        24
    );

    message.setFillColor(sf::Color::White);

    auto bounds = message.getLocalBounds();

    message.setOrigin({
        bounds.position.x + bounds.size.x / 2.f,
        bounds.position.y + bounds.size.y / 2.f
    });

    message.setPosition({640.f, 237.5f});

    target.draw(message);
}
    if (level.isMathTaskOpen()) {
        drawMathTask(target, level);
    }
}

// Отрисовка математического задания
void HUD::drawMathTask(
    sf::RenderTarget& target,
    const Level& level
) const {

    // Затемнение игрового экрана
    drawRectangle(
        target,
        0.f, 0.f,
        static_cast<float>(Config::WINDOW_WIDTH),
        static_cast<float>(Config::WINDOW_HEIGHT),
        sf::Color(0, 0, 0, 190)
    );

    // Панель задания
    drawPanel(
        target,
        240.f, 120.f,
        800.f, 480.f
    );

    // Заголовок
    drawCenteredText(
        target,
        font,
        u8"ЗАДАЧА " +
    std::to_string(level.getSolvedTasks() + 1) +
    "/" +
    std::to_string(level.getTotalTasks()),
        40,
        640.f, 175.f,
        Neon
    );

    // Условие задачи
    drawCenteredText(
        target,
        font,
        level.getMathQuestion(),
        36,
        640.f, 245.f,
        Gold,
        700.f
    );

    // Варианты ответа
    auto answers = level.getMathAnswers();

    for (int i = 0; i < 4; i++) {

        float x = 290.f + (i % 2) * 370.f;
        float y = 310.f + (i / 2) * 90.f;

        drawAnswerButton(target, x, y);

        drawCenteredText(
            target,
            font,
            std::to_string(i + 1) +
                ". " +
                std::to_string(answers[i]),
            28,
            x + 165.f,
            y + 32.5f,
            sf::Color::White
        );
    }
    if (level.getAttemptsLeft() == 1) {
    drawRectangle(
        target,
        290.f, 475.f,
        700.f, 60.f,
        sf::Color(90, 20, 35, 230)
    );

    sf::Text warning(
        font,
        L"Ответ неверный! Осталась 1 попытка",
        24
    );

    warning.setFillColor(sf::Color::White);

    auto bounds = warning.getLocalBounds();

    warning.setOrigin({
        bounds.position.x + bounds.size.x / 2.f,
        bounds.position.y + bounds.size.y / 2.f
    });

    warning.setPosition({640.f, 505.f});

    target.draw(warning);
}
    // Подсказка по управлению
    drawCenteredText(
        target,
        font,
        u8"1–4 — выбрать ответ. ESC — закрыть",
        22,
        640.f, 555.f,
        Neon
    );
}
