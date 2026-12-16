#include "math/Timer.h"

void Timer::start() {
    reset();

    startTime = std::chrono::steady_clock::now();
    running = true;
}

void Timer::pause() {
    if (running) {
        elapsedTime = getElapsedTime();
        running = false;
    }
}

void Timer::resume() {
    if (!running) {
        startTime = std::chrono::steady_clock::now();
        running = true;
    }
}

void Timer::reset() {
    elapsedTime = 0.f;
    running = false;
}

float Timer::getElapsedTime() const {
    if (running) {
        auto currentTime = std::chrono::steady_clock::now();

        std::chrono::duration<float> duration =
            currentTime - startTime;

        return elapsedTime + duration.count();
    }

    return elapsedTime;
}