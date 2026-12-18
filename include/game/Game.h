#pragma once

#include <SFML/Graphics.hpp>
#include "game/Level.h"
#include "game/Menu.h"
#include "game/HUD.h"
#include "common/Difficulty.h"
#include "common/CharacterType.h"

enum class GameState {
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

    GameState state = GameState::MainMenu;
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

public:
    Game();
    void run();
};