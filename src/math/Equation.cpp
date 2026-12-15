#include "math/Equation.h"
#include <random>
#include <algorithm>

void Equation::generate(Difficulty difficulty) {
    static std::mt19937 generator(std::random_device{}());

    std::uniform_int_distribution<int> small(1, 9);
    std::uniform_int_distribution<int> medium(10, 99);
    std::uniform_int_distribution<int> large(100, 999);
    std::uniform_int_distribution<int> coefficient(10, 20);

    int a, b, c, d;
    int answerRange = 5;

    switch (difficulty) {
        case Difficulty::Easy:
            correctAnswer = small(generator);
            b = small(generator);
            c = correctAnswer + b;

            question = "x + " + std::to_string(b) +
                       " = " + std::to_string(c);
            break;

        case Difficulty::Normal:
            correctAnswer = medium(generator);
            a = small(generator);
            b = medium(generator);
            c = a * correctAnswer + b;

            answerRange = 10;

            question = std::to_string(a) + "x + " +
                       std::to_string(b) + " = " +
                       std::to_string(c);
            break;

        case Difficulty::Hard:
            correctAnswer = medium(generator);
            a = coefficient(generator);
            b = large(generator);
            c = small(generator);

            d = (a - c) * correctAnswer + b;

            answerRange = 20;

            question = std::to_string(a) + "x + " +
                       std::to_string(b) + " = " +
                       std::to_string(c) + "x + " +
                       std::to_string(d);
            break;
    }

    answers[0] = correctAnswer;

    std::uniform_int_distribution<int> offset(
        -answerRange, answerRange
    );

    for (int i = 1; i < 4; i++) {
        int wrongAnswer;

        do {
            wrongAnswer = correctAnswer + offset(generator);
        } while (wrongAnswer < 0 ||
                 std::find(answers.begin(),
                           answers.begin() + i,
                           wrongAnswer) != answers.begin() + i);

        answers[i] = wrongAnswer;
    }

    std::shuffle(answers.begin(), answers.end(), generator);
}

std::string Equation::getQuestion() const {
    return question;
}

std::array<int, 4> Equation::getAnswers() const {
    return answers;
}

bool Equation::checkAnswer(int answer) const {
    return answer == correctAnswer;
}