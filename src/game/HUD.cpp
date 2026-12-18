#include "game/HUD.h"
#include "common/Config.h"

#include <stdexcept>
#include <iomanip>
#include <sstream>

// Загрузка шрифта
HUD::HUD() {
    if (!font.openFromFile("assets/fonts/LiberationSans-Regular.ttf")) {
        throw std::runtime_error("Failed to load HUD font");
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
    sf::Text label(font, text, size);

    label.setPosition({x, y});
    label.setFillColor(color);

    target.draw(label);
}

// Отрисовка игрового интерфейса
void HUD::draw(
    sf::RenderTarget& target,
    const Level& level
) const {
    sf::RectangleShape panel({
        static_cast<float>(Config::WINDOW_WIDTH),
        95.f
    });

    panel.setFillColor(sf::Color(15, 20, 32, 230));

    target.draw(panel);

    // Номер уровня
    drawText(
        target,
        "Level: " +
        std::to_string(level.getLevelNumber()) +
        " / " +
        std::to_string(Config::LEVEL_COUNT),
        24, 25.f, 10.f
    );

    // Количество жизней
    drawText(
        target,
        "Lives: " +
        std::to_string(level.getLives()) +
        " / " +
        std::to_string(Config::MAX_LIVES),
        24, 290.f, 10.f,
        sf::Color(255, 100, 100)
    );

    // Собранные монеты
    drawText(
        target,
        "Coins: " +
        std::to_string(level.getCollectedCoins()) +
        " / " +
        std::to_string(level.getTotalCoins()),
        24, 550.f, 10.f,
        sf::Color(255, 215, 0)
    );

    // Секундомер
    std::ostringstream timeText;

    timeText << std::fixed
             << std::setprecision(1)
             << level.getElapsedTime();

    sf::Color timeColor = sf::Color::White;

    if (level.getElapsedTime() > level.getTimeLimit()) {
        timeColor = sf::Color(255, 100, 100);
    }

    drawText(
        target,
        "Time: " +
        timeText.str() +
        " / " +
        std::to_string(
            static_cast<int>(level.getTimeLimit())
        ) +
        " s",
        24, 830.f, 10.f,
        timeColor
    );

    // Статус математического задания
    if (level.isTaskSolved()) {
        drawText(
            target,
            "Math: Solved",
            22, 25.f, 52.f,
            sf::Color(100, 220, 140)
        );
    }
    else {
        drawText(
            target,
            "Math: Not solved",
            22, 25.f, 52.f
        );
    }

    // Количество звёзд
    drawText(
        target,
        "Stars: " +
        std::to_string(level.getStars()) +
        " / 3",
        22, 550.f, 52.f,
        sf::Color(255, 215, 0)
    );

    drawText(
        target,
        "ESC - Pause",
        22, 1050.f, 52.f
    );

    // Математическое задание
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
    sf::RectangleShape overlay({
        static_cast<float>(Config::WINDOW_WIDTH),
        static_cast<float>(Config::WINDOW_HEIGHT)
    });

    overlay.setFillColor(sf::Color(0, 0, 0, 180));

    target.draw(overlay);

    // Панель задания
    sf::RectangleShape taskPanel({800.f, 480.f});

    taskPanel.setPosition({240.f, 120.f});
    taskPanel.setFillColor(sf::Color(35, 45, 65));
    taskPanel.setOutlineColor(sf::Color(100, 130, 180));
    taskPanel.setOutlineThickness(3.f);

    target.draw(taskPanel);

    drawText(
        target,
        "MATH TASK",
        40, 510.f, 145.f
    );

    // Условие задания
    drawText(
        target,
        level.getMathQuestion(),
        36, 290.f, 220.f
    );

    // Получение вариантов ответа
    auto answers = level.getMathAnswers();

    // Отрисовка вариантов ответа
    for (int i = 0; i < 4; i++) {

        float x = 290.f + (i % 2) * 370.f;
        float y = 310.f + (i / 2) * 90.f;

        sf::RectangleShape answerButton({
            330.f, 65.f
        });

        answerButton.setPosition({x, y});
        answerButton.setFillColor(sf::Color(53, 71, 107));
        answerButton.setOutlineColor(sf::Color(101, 125, 166));
        answerButton.setOutlineThickness(2.f);

        target.draw(answerButton);

        drawText(
            target,
            std::to_string(i + 1) +
            ". " +
            std::to_string(answers[i]),
            28, x + 20.f, y + 12.f
        );
    }

    drawText(
        target,
        "Press 1-4 to answer. ESC - Close",
        22, 450.f, 540.f
    );
}