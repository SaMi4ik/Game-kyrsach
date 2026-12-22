#include "game/Game.h"
#include "common/Config.h"

#include <algorithm>

Game::Game()
    : window(sf::VideoMode({Config::WINDOW_WIDTH,
                            Config::WINDOW_HEIGHT}),
             "Math Platformer") {

    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);

    if (clickBuffer.loadFromFile("assets/sounds/effects/click.wav")) {
        clickSound.emplace(clickBuffer);
        clickSound->setVolume(60.f);
    }

    if (menuMusic.openFromFile("assets/sounds/music/Nightwalk.ogg")) {
        menuMusic.setLooping(true);
        menuMusic.setVolume(25.f);
        menuMusic.play();
    }

    if (gameMusic.openFromFile("assets/sounds/music/minimum.ogg")) {
        gameMusic.setLooping(true);
        gameMusic.setVolume(25.f);
    }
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
        updateMusic();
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
            auto previousState = state;

            handleMenuInput(*event);

            if ((state != previousState || !window.isOpen()) && clickSound) {
                clickSound->play();
            }
        }
    }
}

// Обновление игрового состояния
void Game::update(float deltaTime) {
    if (state == GameState::Intro) {
        introElapsed += std::max(0.f, deltaTime);

        // 40 символов в секунду, независимо от FPS
        const std::size_t total = Menu::introStory().getSize();
        if (introVisible < total) {
            introVisible = static_cast<std::size_t>(
                std::min(introElapsed * 25.f, static_cast<float>(total))
            );
        }
        return;
    }

    if (state == GameState::Playing) {
        level.update(deltaTime);

        if (level.isCompleted() || level.isFailed()) {
            state = GameState::Results;
        }
    }
}

// Отрисовка текущего состояния игры
void Game::render() {
    window.clear(sf::Color(25, 30, 45));

    switch (state) {
        case GameState::Intro:
            menu.drawIntro(
                window,
                introVisible,
                static_cast<int>(introElapsed * 2.f) % 2 == 0
            );
            break;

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

            // Постоянное отображение названия района
            if (!level.isMathTaskOpen()) {
            menu.drawDistrict(window, currentLevel);
            }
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
        case GameState::Intro:
            if (key->code == sf::Keyboard::Key::Escape) {
                state = GameState::MainMenu;
            }
            else if (key->code == sf::Keyboard::Key::Enter) {
                if (introVisible < Menu::introStory().getSize()) {
                    // Первое нажатие мгновенно раскрывает весь текст
                    introVisible = Menu::introStory().getSize();
                }
                else {
                    // Второе нажатие открывает обычное главное меню
                    state = GameState::MainMenu;
                }
            }
            break;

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

void Game::updateMusic() {
    bool inGame = state == GameState::Playing ||
                  state == GameState::Paused ||
                  state == GameState::Results;

    if (inGame) {
        menuMusic.stop();

        if (gameMusic.getStatus() != sf::SoundSource::Status::Playing) {
            gameMusic.play();
        }
    }
    else {
        gameMusic.stop();

        if (menuMusic.getStatus() != sf::SoundSource::Status::Playing) {
            menuMusic.play();
        }
    }
}