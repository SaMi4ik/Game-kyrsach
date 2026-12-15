#include "math/Expression.h"
#include <random>
#include <algorithm>

void Expression::generate(Difficulty difficulty) {
    static std::mt19937 generator(std::random_device{}());

    std::uniform_int_distribution<int> small(1, 9);
    std::uniform_int_distribution<int> medium(10, 99);
    std::uniform_int_distribution<int> large(100, 999);

    int a, b, c, d;
    int answerRange = 10;

    switch (difficulty) {
        case Difficulty::Easy:
            a = small(generator);
            b = small(generator);
            c = small(generator);

            correctAnswer = a + b * c;

            question = std::to_string(a) + " + " +
                       std::to_string(b) + " * " +
                       std::to_string(c) + " = ?";
            break;

        case Difficulty::Normal:
            a = medium(generator);
            b = medium(generator);
            c = small(generator);

            correctAnswer = (a + b) * c;
            answerRange = 30;

            question = "(" + std::to_string(a) + " + " +
                       std::to_string(b) + ") * " +
                       std::to_string(c) + " = ?";
            break;

        case Difficulty::Hard:
            a = large(generator);
            b = large(generator);
            c = medium(generator);
            d = large(generator);

            correctAnswer = (a + b) * c - d;
            answerRange = 100;

            question = "(" + std::to_string(a) + " + " +
                       std::to_string(b) + ") * " +
                       std::to_string(c) + " - " +
                       std::to_string(d) + " = ?";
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

std::string Expression::getQuestion() const {
    return question;
}

std::array<int, 4> Expression::getAnswers() const {
    return answers;
}

bool Expression::checkAnswer(int answer) const {
    return answer == correctAnswer;
}