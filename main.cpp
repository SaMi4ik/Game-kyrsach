#include "game/Game.h"

#include <iostream>
#include <exception>

int main() {
    try {
        Game game;

        game.run();
    }
    catch (const std::exception& error) {
        std::cerr << error.what() << std::endl;

        return 1;
    }

    return 0;
}