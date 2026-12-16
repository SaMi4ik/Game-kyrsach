#pragma once

#include "math/MathTask.h"

class Arithmetic : public MathTask {
private:
    std::string question;
    int correctAnswer = 0;
    std::array<int, 4> answers{};

public:
    void generate(Difficulty difficulty) override;
    std::string getQuestion() const override;
    std::array<int, 4> getAnswers() const override;
    bool checkAnswer(int answer) const override;
};