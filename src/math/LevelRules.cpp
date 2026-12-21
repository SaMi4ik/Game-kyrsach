#include "math/LevelRules.h"
#include "common/Config.h"

int LevelRules::calculateStars(
    bool allCoinsCollected,
    bool taskSolved,
    bool timePassed
) const {
    int stars = 0;

    if (allCoinsCollected)
        stars++;

    if (taskSolved)
        stars++;

    if (timePassed)
        stars++;

    return stars;
}

bool LevelRules::canPass(
    int levelNumber,
    int stars,
    bool taskSolved
) const {
    if (levelNumber < 1 || levelNumber > Config::LEVEL_COUNT)
        return false;

    // Математика обязательна на всех уровнях
    if (!taskSolved)
        return false;

    // Первый уровень обучающий
    if (levelNumber == 1)
        return true;

    // На остальных уровнях необходимо минимум 2 звезды
    return stars >= Config::STARS_TO_PASS;
}