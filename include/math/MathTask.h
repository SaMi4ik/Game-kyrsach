#pragma once

#include <string>
#include <array>
#include "common/Difficulty.h"

class MathTask {
public:
    virtual ~MathTask() = default;

    virtual void generate(Difficulty difficulty) = 0;
    virtual std::string getQuestion() const = 0;
    virtual std::array<int, 4> getAnswers() const = 0;
    virtual bool checkAnswer(int answer) const = 0;
};