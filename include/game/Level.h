#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <string>
#include <array>

#include "common/CharacterType.h"
#include "common/Difficulty.h"
#include "physics/Player.h"
#include "physics/Platform.h"
#include "physics/InteractiveObject.h"
#include "math/MathTask.h"
#include "math/Timer.h"
#include "math/LevelRules.h"

class Level {
private:
    Player player{{0.f, 0.f}, {40.f, 60.f}};
    // Текстуры заднего фона
    std::array<sf::Texture, 3> backgroundTextures;
    bool backgroundLoaded = false;

    void loadBackground();
    void drawBackground(sf::RenderTarget& target) const;

    std::vector<Platform> platforms;
    std::vector<std::unique_ptr<InteractiveObject>> interactiveObjects;

    std::unique_ptr<MathTask> mathTask;

    Timer timer;
    LevelRules levelRules;

    sf::Vector2f spawnPosition{0.f, 0.f};

    int levelNumber = 1;
    Difficulty difficulty = Difficulty::Normal;

    int collectedCoins = 0;
    int totalCoins = 0;
    float timeLimit = 0.f;
    int stars = 0;

    int totalTasks = 1;
    int solvedTasks = 0;
    int attemptsLeft = 2;
    sf::Clock doorMessageClock;
    bool doorMessageVisible = false;
    bool taskSolved = false;
    bool completed = false;
    bool mathTaskOpen = false;
    bool paused = false;
    bool restartRequested = false;

    void createLevel();
    void createMathTask();
    void handleCollisions();
    void handleInteractions(bool interactionPressed);

public:
    void load(int levelNumber, Difficulty difficulty);

    void setCharacter(CharacterType type);

    void update(float deltaTime);
    void draw(sf::RenderTarget& target) const;
    void handleInput(const sf::Event& event);

    void restart();
    void pause();
    void resume();

    void collectCoin();
    void damagePlayer();
    void openMathTask();
    void tryFinish();

    bool submitAnswer(int answer);
    void closeMathTask();

    std::string getMathQuestion() const;
    std::array<int, 4> getMathAnswers() const;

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
    int getAttemptsLeft() const {
        return attemptsLeft;
    }
    int getTotalTasks() const {
        return totalTasks;
    }

    int getSolvedTasks() const {
        return solvedTasks;
    }
    bool isFailed() const {
        return restartRequested;
    }
    bool isDoorMessageVisible() const {
        return doorMessageVisible &&
           !taskSolved &&
           doorMessageClock.getElapsedTime().asSeconds() < 3.f;
}
};