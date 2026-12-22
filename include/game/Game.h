#pragma once

#include <SFML/Graphics.hpp>
#include <cstddef>
#include "game/Level.h"
#include "game/Menu.h"
#include "game/HUD.h"
#include "common/Difficulty.h"
#include "common/CharacterType.h"
#include <SFML/Audio.hpp>
#include <optional>

enum class GameState {
    Intro,
    MainMenu,
    DifficultySelection,
    CharacterSelection,
    Rules,
    Playing,
    Paused,
    Results,
    Victory
};

class Game {
private:
    sf::RenderWindow window;

    Level level;
    Menu menu;
    HUD hud;

    GameState state = GameState::Intro;

    // Состояние печатающегося вступления
    float introElapsed = 0.f;
    std::size_t introVisible = 0;
    Difficulty difficulty = Difficulty::Normal;
    CharacterType characterType = CharacterType::Biker;

    int currentLevel = 1;

    void processEvents();
    void update(float deltaTime);
    void render();

    void startGame();
    void nextLevel();
    void restartLevel();

    void handleMenuInput(const sf::Event& event);
    sf::SoundBuffer clickBuffer;
    std::optional<sf::Sound> clickSound;
    sf::Music menuMusic;
    sf::Music gameMusic;

    void updateMusic();

public:
    Game();
    void run();
};