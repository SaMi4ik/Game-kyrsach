#include "game/Level.h"
#include "common/Config.h"

#include "physics/Trap.h"
#include "physics/Pit.h"

#include "math/Coin.h"
#include "math/Door.h"
#include "math/MathTerminal.h"
#include "math/Arithmetic.h"
#include "math/Expression.h"
#include "math/Equation.h"

#include <algorithm>

// Загрузка уровня
void Level::load(int levelNumber, Difficulty difficulty) {
    this->levelNumber = levelNumber;
    this->difficulty = difficulty;

    platforms.clear();
    interactiveObjects.clear();

    collectedCoins = 0;
    totalCoins = 0;
    stars = 0;

    taskSolved = false;
    totalTasks = levelNumber;
    solvedTasks = 0;
    attemptsLeft = 2;
    doorMessageVisible = false;
    completed = false;
    mathTaskOpen = false;
    paused = false;
    restartRequested = false;

    createLevel();
    createMathTask();

    player.reset(spawnPosition);

    loadBackground();

    timer.start();
}

void Level::setCharacter(CharacterType type) {
    player.setCharacter(type);
}
void Level::loadBackground() {
    std::string path = "assets/textures/backgrounds/";

    // Выбор фона в зависимости от номера уровня
    if (levelNumber <= 2) {
        backgroundLoaded =
            backgroundTextures[0].loadFromFile(path + "city1/far-buildings.png") &&
            backgroundTextures[1].loadFromFile(path + "city1/back-buildings.png") &&
            backgroundTextures[2].loadFromFile(path + "city1/foreground.png");
    }
    else if (levelNumber == 3) {
        backgroundLoaded =
            backgroundTextures[0].loadFromFile(path + "city2/back.png") &&
            backgroundTextures[1].loadFromFile(path + "city2/buildings.png") &&
            backgroundTextures[2].loadFromFile(path + "city2/front.png");
    }
    else {
        backgroundLoaded =
            backgroundTextures[0].loadFromFile(path + "city3/back.png") &&
            backgroundTextures[1].loadFromFile(path + "city3/middle.png") &&
            backgroundTextures[2].loadFromFile(path + "city3/foreground.png");
    }

    // Сохраняем чёткость пиксельной графики
    for (auto& texture : backgroundTextures) {
        texture.setSmooth(false);
    }
}

// Создание игровых объектов
void Level::createLevel() {
    spawnPosition = {50.f, 590.f};

    switch (levelNumber) {
    case 1:
        timeLimit = 60.f;

        platforms.emplace_back(
            sf::Vector2f{0.f, 650.f},
            sf::Vector2f{1280.f, 70.f}
        );

        platforms.emplace_back(
            sf::Vector2f{250.f, 550.f},
            sf::Vector2f{200.f, 20.f}
        );

        interactiveObjects.push_back(
            std::make_unique<Coin>(
                sf::Vector2f{320.f, 510.f},
                sf::Vector2f{25.f, 25.f}
            )
        );

        interactiveObjects.push_back(
            std::make_unique<Trap>(
                sf::Vector2f{520.f, 620.f},
                sf::Vector2f{60.f, 30.f}
            )
        );

        totalCoins = 1;
        break;

    case 2:
        timeLimit = 60.f;

        platforms.emplace_back(
            sf::Vector2f{0.f, 650.f},
            sf::Vector2f{500.f, 70.f}
        );

        platforms.emplace_back(
            sf::Vector2f{600.f, 650.f},
            sf::Vector2f{680.f, 70.f}
        );

        platforms.emplace_back(
            sf::Vector2f{220.f, 550.f},
            sf::Vector2f{200.f, 20.f}
        );

        platforms.emplace_back(
            sf::Vector2f{720.f, 550.f},
            sf::Vector2f{180.f, 20.f}
        );

        interactiveObjects.push_back(
            std::make_unique<Pit>(
                sf::Vector2f{500.f, 680.f},
                sf::Vector2f{100.f, 100.f}
            )
        );

        interactiveObjects.push_back(
            std::make_unique<Trap>(
                sf::Vector2f{650.f, 620.f},
                sf::Vector2f{60.f, 30.f}
            )
        );

        interactiveObjects.push_back(
            std::make_unique<Coin>(
                sf::Vector2f{300.f, 510.f},
                sf::Vector2f{25.f, 25.f}
            )
        );

        interactiveObjects.push_back(
            std::make_unique<Coin>(
                sf::Vector2f{800.f, 510.f},
                sf::Vector2f{25.f, 25.f}
            )
        );

        totalCoins = 2;
        break;

    case 3:
        timeLimit = 90.f;

        platforms.emplace_back(
            sf::Vector2f{0.f, 650.f},
            sf::Vector2f{350.f, 70.f}
        );

        platforms.emplace_back(
            sf::Vector2f{450.f, 650.f},
            sf::Vector2f{350.f, 70.f}
        );

        platforms.emplace_back(
            sf::Vector2f{900.f, 650.f},
            sf::Vector2f{380.f, 70.f}
        );

        platforms.emplace_back(
            sf::Vector2f{180.f, 550.f},
            sf::Vector2f{180.f, 20.f}
        );

        platforms.emplace_back(
            sf::Vector2f{380.f, 450.f},
            sf::Vector2f{180.f, 20.f}
        );

        platforms.emplace_back(
            sf::Vector2f{620.f, 550.f},
            sf::Vector2f{180.f, 20.f}
        );

        interactiveObjects.push_back(
            std::make_unique<Pit>(
                sf::Vector2f{350.f, 680.f},
                sf::Vector2f{100.f, 100.f}
            )
        );

        interactiveObjects.push_back(
            std::make_unique<Pit>(
                sf::Vector2f{800.f, 680.f},
                sf::Vector2f{100.f, 100.f}
            )
        );
        interactiveObjects.push_back(
            std::make_unique<Trap>(
                sf::Vector2f{560.f, 620.f},
                sf::Vector2f{60.f, 30.f}
            )
        );

        interactiveObjects.push_back(
            std::make_unique<Coin>(
                sf::Vector2f{240.f, 510.f},
                sf::Vector2f{25.f, 25.f}
            )
        );

        interactiveObjects.push_back(
            std::make_unique<Coin>(
                sf::Vector2f{450.f, 410.f},
                sf::Vector2f{25.f, 25.f}
            )
        );

        interactiveObjects.push_back(
            std::make_unique<Coin>(
                sf::Vector2f{700.f, 510.f},
                sf::Vector2f{25.f, 25.f}
            )
        );

        totalCoins = 3;
        break;

    case 4:
        timeLimit = 120.f;

        platforms.emplace_back(
            sf::Vector2f{0.f, 650.f},
            sf::Vector2f{300.f, 70.f}
        );

        platforms.emplace_back(
            sf::Vector2f{410.f, 650.f},
            sf::Vector2f{350.f, 70.f}
        );

        platforms.emplace_back(
            sf::Vector2f{870.f, 650.f},
            sf::Vector2f{410.f, 70.f}
        );

        platforms.emplace_back(
            sf::Vector2f{160.f, 550.f},
            sf::Vector2f{180.f, 20.f}
        );

        platforms.emplace_back(
            sf::Vector2f{360.f, 450.f},
            sf::Vector2f{180.f, 20.f}
        );

        platforms.emplace_back(
            sf::Vector2f{560.f, 350.f},
            sf::Vector2f{180.f, 20.f}
        );

        platforms.emplace_back(
            sf::Vector2f{780.f, 450.f},
            sf::Vector2f{180.f, 20.f}
        );

        platforms.emplace_back(
            sf::Vector2f{980.f, 550.f},
            sf::Vector2f{180.f, 20.f}
        );

        interactiveObjects.push_back(
            std::make_unique<Pit>(
                sf::Vector2f{300.f, 680.f},
                sf::Vector2f{110.f, 100.f}
            )
        );

        interactiveObjects.push_back(
            std::make_unique<Pit>(
                sf::Vector2f{760.f, 680.f},
                sf::Vector2f{110.f, 100.f}
            )
        );

        interactiveObjects.push_back(
            std::make_unique<Trap>(
                sf::Vector2f{500.f, 620.f},
                sf::Vector2f{70.f, 30.f}
            )
        );

        interactiveObjects.push_back(
            std::make_unique<Trap>(
                sf::Vector2f{890.f, 620.f},
                sf::Vector2f{60.f, 30.f}
            )
        );

        interactiveObjects.push_back(
            std::make_unique<Coin>(
                sf::Vector2f{230.f, 510.f},
                sf::Vector2f{25.f, 25.f}
            )
        );

        interactiveObjects.push_back(
            std::make_unique<Coin>(
                sf::Vector2f{430.f, 410.f},
                sf::Vector2f{25.f, 25.f}
            )
        );

        interactiveObjects.push_back(
            std::make_unique<Coin>(
                sf::Vector2f{630.f, 310.f},
                sf::Vector2f{25.f, 25.f}
            )
        );

        interactiveObjects.push_back(
            std::make_unique<Coin>(
                sf::Vector2f{850.f, 410.f},
                sf::Vector2f{25.f, 25.f}
            )
        );

        interactiveObjects.push_back(
            std::make_unique<Coin>(
                sf::Vector2f{1050.f, 510.f},
                sf::Vector2f{25.f, 25.f}
            )
        );

        totalCoins = 5;
        break;
    }

    // Математический терминал
    interactiveObjects.push_back(
        std::make_unique<MathTerminal>(
            sf::Vector2f{1100.f, 590.f},
            sf::Vector2f{45.f, 60.f}
        )
    );

    // Дверь выхода
    interactiveObjects.push_back(
        std::make_unique<Door>(
            sf::Vector2f{1210.f, 570.f},
            sf::Vector2f{50.f, 80.f}
        )
    );
}
// Создание математического задания
void Level::createMathTask() {
    if (levelNumber <= 2) {
        mathTask = std::make_unique<Arithmetic>();
    }
    else if (levelNumber == 3) {
        mathTask = std::make_unique<Expression>();
    }
    else {
        mathTask = std::make_unique<Equation>();
    }

    mathTask->generate(difficulty);
}

// Обновление игрового уровня
void Level::update(float deltaTime) {
    if (paused || completed || mathTaskOpen) {
        return;
    }

    if (restartRequested) {
        return;
    }
    

    deltaTime = std::clamp(deltaTime, 0.f, 0.02f);

    float direction = 0.f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        direction -= 1.f;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        direction += 1.f;
    }

    player.move(direction);

    sf::Vector2f oldPosition = player.getPosition();

    player.update(deltaTime);

    sf::Vector2f position = player.getPosition();
    sf::Vector2f velocity = player.getVelocity();
    sf::Vector2f size = player.getSize();

    // Горизонтальные столкновения
    player.setPosition({position.x, oldPosition.y});

    for (const Platform& platform : platforms) {
        if (player.getBounds().findIntersection(
                platform.getBounds())) {

            if (velocity.x > 0.f) {
                position.x =
                    platform.getPosition().x - size.x;
            }
            else if (velocity.x < 0.f) {
                position.x =
                    platform.getPosition().x +
                    platform.getSize().x;
            }

            velocity.x = 0.f;

            player.setPosition({
                position.x, oldPosition.y
            });
        }
    }

    player.setPosition(position);
    player.setVelocity(velocity);

    handleCollisions();

    // Падение за пределы уровня
    if (player.getPosition().y > Config::WINDOW_HEIGHT) {
        damagePlayer();
    }
    else {
        handleInteractions(false);
    }

    if (restartRequested) {
        return;
    }

    stars = levelRules.calculateStars(
        collectedCoins == totalCoins,
        taskSolved,
        timer.getElapsedTime() <= timeLimit
    );
}

// Вертикальные столкновения и границы уровня
void Level::handleCollisions() {
    sf::Vector2f position = player.getPosition();
    sf::Vector2f velocity = player.getVelocity();
    sf::Vector2f size = player.getSize();

    player.setOnGround(false);

    for (const Platform& platform : platforms) {
        if (player.getBounds().findIntersection(
                platform.getBounds())) {

            if (velocity.y > 0.f) {
                position.y =
                    platform.getPosition().y - size.y;

                player.setOnGround(true);
            }
            else if (velocity.y < 0.f) {
                position.y =
                    platform.getPosition().y +
                    platform.getSize().y;
            }

            velocity.y = 0.f;
            player.setPosition(position);
        }
    }

    if (position.x < 0.f) {
        position.x = 0.f;
        velocity.x = 0.f;
    }

    if (position.x + size.x > Config::WINDOW_WIDTH) {
        position.x = Config::WINDOW_WIDTH - size.x;
        velocity.x = 0.f;
    }

    player.setPosition(position);
    player.setVelocity(velocity);
}

// Взаимодействие с игровыми объектами
void Level::handleInteractions(bool interactionPressed) {
    for (auto& object : interactiveObjects) {
        if (!player.getBounds().findIntersection(
                object->getBounds())) {
            continue;
        }

        if (object->requiresInput() != interactionPressed) {
            continue;
        }

        int previousLives = player.getLives();

        object->interact(player, *this);
        if (player.getLives() != previousLives ||
            restartRequested ||
            completed ||
            mathTaskOpen) {
            break;
        }
    }
}

// Обработка нажатий клавиш
void Level::handleInput(const sf::Event& event) {
    if (paused || completed || restartRequested) {
        return;
    }

    const auto* key =
        event.getIf<sf::Event::KeyPressed>();

    if (!key) {
        return;
    }

    if (mathTaskOpen) {
        std::array<int, 4> answers = getMathAnswers();

        switch (key->code) {
        case sf::Keyboard::Key::Num1:
            submitAnswer(answers[0]);
            break;

        case sf::Keyboard::Key::Num2:
            submitAnswer(answers[1]);
            break;

        case sf::Keyboard::Key::Num3:
            submitAnswer(answers[2]);
            break;

        case sf::Keyboard::Key::Num4:
            submitAnswer(answers[3]);
            break;

        case sf::Keyboard::Key::Escape:
            closeMathTask();
            break;

        default:
            break;
        }

        return;
    }

    if (key->code == sf::Keyboard::Key::Space ||
        key->code == sf::Keyboard::Key::W ||
        key->code == sf::Keyboard::Key::Up) {
        player.jump();
    }

    if (key->code == sf::Keyboard::Key::E) {
        handleInteractions(true);
    }
}

// Отрисовка уровня
void Level::draw(sf::RenderTarget& target) const {
    // Отрисовка заднего фона
    drawBackground(target);

    // Отрисовка платформ
    for (const Platform& platform : platforms) {
        platform.draw(target);
    }

    // Отрисовка интерактивных объектов
    for (const auto& object : interactiveObjects) {
        object->draw(target);
    }

    // Отрисовка персонажа
    player.draw(target);
}

// Перезапуск уровня
void Level::restart() {
    load(levelNumber, difficulty);
}

// Пауза
void Level::pause() {
    if (!paused && !completed) {
        paused = true;
        timer.pause();
    }
}

// Продолжение игры
void Level::resume() {
    if (paused && !completed) {
        paused = false;
        timer.resume();
    }
}

// Сбор монеты
void Level::collectCoin() {
    if (collectedCoins < totalCoins) {
        collectedCoins++;
    }
}

// Получение урона
void Level::damagePlayer() {
    if (restartRequested || completed) {
        return;
    }

    player.loseLife();

    if (player.isAlive()) {
        player.respawn(spawnPosition);
    }
    else {
        restartRequested = true;
        mathTaskOpen = false;
        timer.pause();
    }
}

// Открытие математического задания
void Level::openMathTask() {
    if (!taskSolved && mathTask) {
        mathTaskOpen = true;
        player.move(0.f);
    }
}

// Закрытие математического задания
void Level::closeMathTask() {
    mathTaskOpen = false;
}

// Проверка ответа
bool Level::submitAnswer(int answer) {
    if (!mathTaskOpen || !mathTask || restartRequested) {
        return false;
    }

    if (mathTask->checkAnswer(answer)) {
        solvedTasks++;
        attemptsLeft = 2;

        if (solvedTasks >= totalTasks) {
            taskSolved = true;
            mathTaskOpen = false;
        }
        else {
            createMathTask();
        }

        return true;
    }

    attemptsLeft--;

    if (attemptsLeft <= 0) {
        mathTaskOpen = false;
        restartRequested = true;
        timer.pause();
    }

    return false;
}

// Проверка условий прохождения
void Level::tryFinish() {
    if (!taskSolved) {
        doorMessageVisible = true;
        doorMessageClock.restart();
        return;
    }
    stars = levelRules.calculateStars(
        collectedCoins == totalCoins,
        taskSolved,
        timer.getElapsedTime() <= timeLimit
    );

    if (levelRules.canPass(
            levelNumber, stars, taskSolved)) {
        completed = true;
        timer.pause();
    }
}

// Получение математического задания
std::string Level::getMathQuestion() const {
    if (mathTask) {
        return mathTask->getQuestion();
    }

    return "";
}

// Получение вариантов ответа
std::array<int, 4> Level::getMathAnswers() const {
    if (mathTask) {
        return mathTask->getAnswers();
    }

    return {0, 0, 0, 0};
}

// Получение информации об уровне
int Level::getLevelNumber() const {
    return levelNumber;
}

int Level::getLives() const {
    return player.getLives();
}

int Level::getCollectedCoins() const {
    return collectedCoins;
}

int Level::getTotalCoins() const {
    return totalCoins;
}

float Level::getElapsedTime() const {
    return timer.getElapsedTime();
}

float Level::getTimeLimit() const {
    return timeLimit;
}

int Level::getStars() const {
    return stars;
}

bool Level::isTaskSolved() const {
    return taskSolved;
}
bool Level::isCompleted() const {
    return completed;
}

bool Level::isMathTaskOpen() const {
    return mathTaskOpen;
}
// Отрисовка заднего фона
void Level::drawBackground(sf::RenderTarget& target) const {
    if (!backgroundLoaded) {
        return;
    }

    for (const auto& texture : backgroundTextures) {
        sf::Sprite sprite(texture);
        sf::Vector2u textureSize = texture.getSize();

        if (levelNumber <= 2) {
            float scale = static_cast<float>(Config::WINDOW_WIDTH)
                        / textureSize.x;

            sprite.setScale({scale, scale});
            sprite.setPosition({
                0.f,
                650.f - textureSize.y * scale
            });

            target.draw(sprite);
        }
        else if (levelNumber == 3) {
            sprite.setScale({
                static_cast<float>(Config::WINDOW_WIDTH) / textureSize.x,
                650.f / textureSize.y
            });

            sprite.setPosition({0.f, 0.f});
            target.draw(sprite);
        }
        else {
            float scale = 650.f / textureSize.y;
            float width = textureSize.x * scale;

            sprite.setScale({scale, scale});

            for (float x = 0.f; x < Config::WINDOW_WIDTH; x += width) {
                sprite.setPosition({x, 0.f});
                target.draw(sprite);
            }
        }
    }
}