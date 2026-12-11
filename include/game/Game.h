#pragma once

#include <SFML/Graphics.hpp>
#include "game/Level.h"
#include "game/Menu.h"
#include "game/HUD.h"
#include "common/Difficulty.h"

class Game {
private:
    sf::RenderWindow window;

    Level level;
    Menu menu;
    HUD hud;

    Difficulty difficulty = Difficulty::Normal;
    int currentLevel = 1;

    void processEvents();
    void update(float deltaTime);
    void render();

    void startGame();
    void nextLevel();
    void restartLevel();

public:
    Game();

    void run();
};