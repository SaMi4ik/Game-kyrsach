#pragma once

#include <SFML/Graphics.hpp>
#include "common/Difficulty.h"

class Level {
public:
    void load(int levelNumber, Difficulty difficulty);

    void update(float deltaTime);
    void draw(sf::RenderTarget& target) const;

    void restart();
    void pause();
    void resume();

    void collectCoin();
    void damagePlayer();
    void openMathTask();
    void tryFinish();

    int getLevelNumber() const;
    int getLives() const;
    int getCollectedCoins() const;
    int getTotalCoins() const;
    float getElapsedTime() const;
    float getTimeLimit() const;
    int getStars() const;

    bool isTaskSolved() const;
    bool isCompleted() const;
    bool isMathTaskOpen() const;
};