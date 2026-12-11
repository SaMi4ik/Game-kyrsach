#pragma once

#include "math/MathTask.h"

class Expression : public MathTask {
public:
    void generate(Difficulty difficulty) override;
    std::string getQuestion() const override;
    std::array<int, 4> getAnswers() const override;
    bool checkAnswer(int answer) const override;
};