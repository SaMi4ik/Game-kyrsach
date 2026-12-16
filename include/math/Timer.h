#pragma once

#include <chrono>

class Timer {
private:
    std::chrono::steady_clock::time_point startTime;
    float elapsedTime = 0.f;
    bool running = false;

public:
    void start();
    void pause();
    void resume();
    void reset();

    float getElapsedTime() const;
};