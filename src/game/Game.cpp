#include "game/Game.h"
#include "common/Config.h"

Game::Game()
    : window(sf::VideoMode({Config::WINDOW_WIDTH,
                            Config::WINDOW_HEIGHT}),
             "Math Platformer") {
    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);
}

// Основной игровой цикл
void Game::run() {
    sf::Clock clock;

    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();

        processEvents();

        if (!window.isOpen()) {
            break;
        }

        update(deltaTime);
        render();
    }
}

// Обработка событий
void Game::processEvents() {
    while (const auto event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
            return;
        }

        if (state == GameState::Playing) {
            const auto* key = event->getIf<sf::Event::KeyPressed>();

            if (key &&
                key->code == sf::Keyboard::Key::Escape &&
                !level.isMathTaskOpen()) {
                level.pause();
                state = GameState::Paused;
            }
            else {
                level.handleInput(*event);
            }
        }
        else {
            handleMenuInput(*event);
        }
    }
}

// Обновление игрового состояния
void Game::update(float deltaTime) {
    if (state == GameState::Playing) {
        level.update(deltaTime);

        if (level.isCompleted()) {
            state = GameState::Results;
        }
    }
}

// Отрисовка текущего состояния игры
void Game::render() {
    window.clear(sf::Color(25, 30, 45));

    switch (state) {
        case GameState::MainMenu:
            menu.drawMain(window);
            break;

        case GameState::DifficultySelection:
            menu.drawDifficulty(window);
            break;

        case GameState::CharacterSelection:
            menu.drawCharacterSelection(window);
            break;

        case GameState::Rules:
            menu.drawRules(window);
            break;

        case GameState::Playing:
            level.draw(window);
            hud.draw(window, level);
            break;

        case GameState::Paused:
            level.draw(window);
            hud.draw(window, level);
            menu.drawPause(window);
            break;

        case GameState::Results:
            menu.drawResults(window, level.getStars(),
                             level.isCompleted());
            break;

        case GameState::Victory:
            menu.drawVictory(window);
            break;
    }

    window.display();
}

// Начало новой игры
void Game::startGame() {
    currentLevel = 1;

    level.setCharacter(characterType);
    level.load(currentLevel, difficulty);

    state = GameState::Playing;
}

// Переход на следующий уровень
void Game::nextLevel() {
    if (currentLevel >= Config::LEVEL_COUNT) {
        state = GameState::Victory;
        return;
    }

    currentLevel++;
    level.load(currentLevel, difficulty);

    state = GameState::Playing;
}

// Перезапуск текущего уровня
void Game::restartLevel() {
    level.restart();
    state = GameState::Playing;
}

// Обработка управления в меню
void Game::handleMenuInput(const sf::Event& event) {
    const auto* key = event.getIf<sf::Event::KeyPressed>();

    if (!key) {
        return;
    }

    switch (state) {
        case GameState::MainMenu:
            if (key->code == sf::Keyboard::Key::Num1) {
                state = GameState::DifficultySelection;
            }
            else if (key->code == sf::Keyboard::Key::Num2) {
                state = GameState::Rules;
            }
            else if (key->code == sf::Keyboard::Key::Num3 ||
                     key->code == sf::Keyboard::Key::Escape) {
                window.close();
            }
            break;

        case GameState::DifficultySelection:
            if (key->code == sf::Keyboard::Key::Num1) {
                difficulty = Difficulty::Easy;
                state = GameState::CharacterSelection;
            }
            else if (key->code == sf::Keyboard::Key::Num2) {
                difficulty = Difficulty::Normal;
                state = GameState::CharacterSelection;
            }
            else if (key->code == sf::Keyboard::Key::Num3) {
                difficulty = Difficulty::Hard;
                state = GameState::CharacterSelection;
            }
            else if (key->code == sf::Keyboard::Key::Escape) {
                state = GameState::MainMenu;
            }
            break;

        case GameState::CharacterSelection:
            if (key->code == sf::Keyboard::Key::Num1) {
                characterType = CharacterType::Biker;
                startGame();
            }
            else if (key->code == sf::Keyboard::Key::Num2) {
                characterType = CharacterType::Punk;
                startGame();
            }
            else if (key->code == sf::Keyboard::Key::Num3) {
                characterType = CharacterType::Cyborg;
                startGame();
            }
            else if (key->code == sf::Keyboard::Key::Escape) {
                state = GameState::DifficultySelection;
            }
            break;

        case GameState::Rules:
            if (key->code == sf::Keyboard::Key::Escape ||
                key->code == sf::Keyboard::Key::Enter) {
                state = GameState::MainMenu;
            }
            break;

        case GameState::Paused:
            if (key->code == sf::Keyboard::Key::Num1 ||
                key->code == sf::Keyboard::Key::Escape) {
                level.resume();
                state = GameState::Playing;
            }
            else if (key->code == sf::Keyboard::Key::Num2) {
                restartLevel();
            }
            else if (key->code == sf::Keyboard::Key::Num3) {
                state = GameState::MainMenu;
            }
            break;

        case GameState::Results:
            if (key->code == sf::Keyboard::Key::Num1 ||
                key->code == sf::Keyboard::Key::Enter) {
                nextLevel();
            }
            else if (key->code == sf::Keyboard::Key::Num2) {
                restartLevel();
            }
            else if (key->code == sf::Keyboard::Key::Num3) {
                state = GameState::MainMenu;
            }
            break;

        case GameState::Victory:
            if (key->code == sf::Keyboard::Key::Enter ||
                key->code == sf::Keyboard::Key::Escape) {
                state = GameState::MainMenu;
            }
            break;

        case GameState::Playing:
            break;
    }
}