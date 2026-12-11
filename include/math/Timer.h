#pragma once

class Timer {
public:
    void start();
    void pause();
    void resume();
    void reset();

    float getElapsedTime() const;
};