#pragma once

class LevelRules {
public:
    int calculateStars(
        bool allCoinsCollected,
        bool taskSolved,
        bool timePassed
    ) const;

    bool canPass(
        int levelNumber,
        int stars,
        bool taskSolved
    ) const;
};