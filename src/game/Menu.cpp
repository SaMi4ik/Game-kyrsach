
#include "game/Menu.h"
#include "common/Config.h"

#include <stdexcept>
#include <algorithm>

// Цвета интерфейса
namespace {
    const sf::Color Neon(100, 225, 240);
    const sf::Color Gold(255, 215, 70);
    const sf::Color LightText(220, 235, 245);

    // Центрирование Unicode-текста (в том числе кириллицы)
    void drawStoryText(
        sf::RenderTarget& target,
        const sf::Font& font,
        const sf::String& text,
        unsigned int size,
        float x,
        float y,
        sf::Color color
    ) {
        sf::Text label(font, text, size);
        const sf::FloatRect bounds = label.getLocalBounds();
        label.setOrigin({
            bounds.position.x + bounds.size.x / 2.f,
            bounds.position.y + bounds.size.y / 2.f
        });
        label.setPosition({x, y});
        label.setFillColor(color);
        target.draw(label);
    }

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
    // Преобразуем UTF-8 в Unicode для корректного отображения кириллицы.
    sf::Text label(font, sf::String::fromUtf8(text.begin(), text.end()), size);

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
    // Преобразуем UTF-8 в Unicode для корректного отображения кириллицы.
    sf::Text label(font, sf::String::fromUtf8(text.begin(), text.end()), size);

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
        target, u8"НЕЙРОПОЛИС",
        52, 640.f, 125.f, Neon
    );

    drawCenteredText(
        target, u8"Код свободы",
        24, 640.f, 185.f, LightText
    );

    drawButton(target, u8"1. Играть", 440.f, 250.f);
    drawButton(target, u8"2. Правила", 440.f, 340.f);
    drawButton(target, u8"3. Выход", 440.f, 430.f);

    drawCenteredText(
        target, u8"Нажмите 1, 2 или 3",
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
        target, u8"ВЫБОР СЛОЖНОСТИ",
        42, 640.f, 135.f, Neon
    );

    drawButton(target, u8"1. Лёгкая", 440.f, 250.f);
    drawButton(target, u8"2. Обычная", 440.f, 340.f);
    drawButton(target, u8"3. Сложная", 440.f, 430.f);

    drawCenteredText(
        target, u8"ESC — Назад",
        22, 640.f, 610.f, LightText
    );
}

// Выбор персонажа
void Menu::drawCharacterSelection(
    sf::RenderTarget& target
) const {
    drawBackground(target);

    drawCenteredText(
        target, u8"ВЫБОР ПЕРСОНАЖА",
        52, 640.f, 110.f, Neon
    );

    std::string names[] = {
        u8"1. Байкер",
        u8"2. Панк",
        u8"3. Киборг"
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
        target, u8"Для выбора нажмите 1, 2 или 3",
        24, 640.f, 605.f, LightText
    );

    drawCenteredText(
        target, u8"ESC — Назад",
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
        target, u8"ПАУЗА",
        52, 640.f, 135.f, Neon
    );

    drawButton(target, u8"1. Продолжить", 440.f, 250.f);
    drawButton(target, u8"2. Начать заново", 440.f, 340.f);
    drawButton(target, u8"3. Главное меню", 440.f, 430.f);

    drawCenteredText(
        target, u8"ESC — Продолжить",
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
        target, u8"ПРАВИЛА ИГРЫ",
        48, 640.f, 85.f, Neon
    );

    drawText(target, u8"Управление:",
        30, 120.f, 140.f, Neon);

    drawText(target, u8"A / D или стрелки — движение",
        24, 120.f, 190.f);

    drawText(target, u8"Пробел / W / ↑ — прыжок",
        24, 120.f, 230.f);

    drawText(target, u8"E — Взаимодействие",
        24, 120.f, 270.f);

    drawText(target, u8"ESC — Пауза",
        24, 120.f, 310.f);

    drawText(target, u8"Цели уровня:",
        30, 650.f, 140.f, Gold);

    drawText(target, u8"Все кристаллы — 1 звезда",
        24, 650.f, 190.f);

    drawText(target, u8"Все задачи — 1 звезда",
        24, 650.f, 230.f);

    drawText(target, u8"Уложиться во время — 1 звезда",
        24, 650.f, 270.f);

    drawText(
        target,
        u8"Для прохождения уровней 2–4 нужно не менее 2 звёзд.",
        24, 120.f, 400.f
    );

    drawText(
        target,
        u8"Решение всех задач обязательно на каждом уровне.",
        24, 120.f, 440.f
    );

    drawText(
        target,
        u8"На каждом уровне у вас 3 жизни.",
        24, 120.f, 480.f
    );

    drawText(
        target,
        u8"На одну задачу даётся 2 попытки. Количество задач равно номеру уровня.",
        24, 120.f, 520.f
    );

    drawText(
        target,
        u8"При потере всех жизней или двух ошибках в одной задаче — поражение.",
        24, 120.f, 560.f
    );

    drawCenteredText(
        target, u8"ESC / ENTER — Назад",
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
            target, u8"УРОВЕНЬ ПРОЙДЕН",
            44, 640.f, 105.f,
            sf::Color(100, 235, 150)
        );
    }
    else {
        drawCenteredText(
            target, u8"ВЫ ПРОИГРАЛИ",
            48, 640.f, 105.f,
            sf::Color(255, 85, 100)
        );
    }

    drawCenteredText(
        target,
        u8"Звёзды: " + std::to_string(stars) + " / 3",
        40, 640.f, 205.f, Gold
    );

    if (passed) {
        drawButton(
            target, u8"1. Продолжить", 440.f, 280.f
        );
    }

    drawButton(
        target, u8"2. Заново", 440.f, 370.f
    );

    drawButton(
        target, u8"3. Главное меню", 440.f, 460.f
    );
}

// Текст сюжетного вступления. UTF-32 хранит русские буквы целиком.
const sf::String& Menu::introStory() {
    static const sf::String story(
        U"2084 год. Нейрополис - технологический мегаполис будущего\n"
        U"некогда считавшийся вершиной человеческого прогресса.\n"
        U"Теперь город полностью захвачен искусственным интеллектом.\n\n"
        U"Четыре района изолированы. Порталы защищены математическими шифрами.\n"
        U"Ты - хакер, бросивший вызов системе. Собирай кристаллы данных,\n"
        U"обходи ловушки и решай задачи в терминалах, чтобы открыть путь.\n\n"
        U"Четыре района. Одна миссия.\n"
        U"Доберись до центрального ядра и верни Нейрополису свободу."
    );
    return story;
}

// Сюжетный экран перед главным меню
void Menu::drawIntro(
    sf::RenderTarget& target,
    std::size_t visibleCharacters,
    bool cursorVisible
) const {
    drawBackground(target);
    drawPanel(target, 105.f, 55.f, 1070.f, 610.f);

    drawStoryText(target, font, U"НЕЙРОПОЛИС / 2084", 21,
                  640.f, 103.f, Neon);
    drawStoryText(target, font, U"КОД СВОБОДЫ", 43,
                  640.f, 153.f, Gold);

    sf::RectangleShape divider({930.f, 2.f});
    divider.setPosition({175.f, 187.f});
    divider.setFillColor(Neon);
    target.draw(divider);

    const sf::String& story = introStory();
    const std::size_t count = std::min(visibleCharacters, story.getSize());
    sf::Text label(font, story.substring(0, count), 27);
    label.setPosition({165.f, 213.f});
    label.setLineSpacing(1.12f);
    label.setFillColor(LightText);
    target.draw(label);

    // Мигающий курсор в конце уже напечатанной части
    if (cursorVisible) {
        const sf::Vector2f cursorPosition = label.findCharacterPos(count);
        sf::RectangleShape cursor({3.f, 27.f});
        cursor.setPosition({cursorPosition.x + 3.f, cursorPosition.y + 5.f});
        cursor.setFillColor(Neon);
        target.draw(cursor);
    }

    drawStoryText(
        target, font,
        count < story.getSize()
            ? U"ENTER — показать весь текст"
            : U"ENTER — продолжить",
        24, 640.f, 594.f, Neon
    );

    drawStoryText(target, font, U"ESC — пропустить вступление",
                  20, 640.f, 631.f, LightText);
}

/// Отображение названия текущего района
void Menu::drawDistrict(
    sf::RenderTarget& target,
    int levelNumber
) const {
    static const std::array<sf::String, 4> names = {
        sf::String(U"Район 1 - Неоновые улицы"),
        sf::String(U"Район 2 - Красный сектор"),
        sf::String(U"Район 3 - Технологический район"),
        sf::String(U"Район 4 - Центральное ядро Нейрополиса")
    };

    if (levelNumber < 1 ||
        levelNumber > static_cast<int>(names.size())) {
        return;
    }

    sf::RectangleShape banner({640.f, 46.f});

    banner.setPosition({320.f, 105.f});
    banner.setFillColor(sf::Color(12, 20, 35, 235));
    banner.setOutlineColor(Neon);
    banner.setOutlineThickness(1.f);

    target.draw(banner);

    drawStoryText(
        target,
        font,
        names[levelNumber - 1],
        24,
        640.f, 128.f,
        Neon
    );
}
// Финальный экран победы
void Menu::drawVictory(
    sf::RenderTarget& target
) const {
    drawBackground(target);

    drawPanel(target, 225.f, 75.f, 830.f, 570.f);

    drawStoryText(
        target, font, U"СИСТЕМА ВЗЛОМАНА", 42,
        640.f, 165.f, Neon
    );

    drawStoryText(
        target, font, U"МИССИЯ ВЫПОЛНЕНА", 47,
        640.f, 239.f, Gold
    );

    drawStoryText(
        target, font, U"Все порталы разблокированы.", 29,
        640.f, 330.f, LightText
    );

    drawStoryText(
        target, font, U"Центральное ядро обезврежено.", 29,
        640.f, 375.f, LightText
    );

    drawStoryText(
        target, font, U"Нейрополис вновь свободен!", 31,
        640.f, 420.f, Neon
    );

    drawPanel(target, 400.f, 505.f, 480.f, 76.f);

    drawStoryText(
        target, font, U"ENTER — Главное меню", 27,
        640.f, 543.f, LightText
    );
}
