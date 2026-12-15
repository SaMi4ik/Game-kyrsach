#include "math/Arithmetic.h"
#include <random>
#include <algorithm>

void Arithmetic::generate(Difficulty difficulty) {
    static std::mt19937 generator(std::random_device{}());

    int minNumber = 1;
    int maxNumber = 10;
    int minMultiply = 1;
    int maxMultiply = 5;

    switch (difficulty) {
        case Difficulty::Easy:
            minNumber = 1;
            maxNumber = 10;
            minMultiply = 1;
            maxMultiply = 5;
            break;

        case Difficulty::Normal:
            minNumber = 10;
            maxNumber = 99;
            minMultiply = 2;
            maxMultiply = 10;
            break;

        case Difficulty::Hard:
            minNumber = 100;
            maxNumber = 999;
            minMultiply = 10;
            maxMultiply = 99;
            break;
    }

    std::uniform_int_distribution<int> operation(0, 2);
    int op = operation(generator);

    int minimum = (op == 2) ? minMultiply : minNumber;
    int maximum = (op == 2) ? maxMultiply : maxNumber;

    std::uniform_int_distribution<int> numbers(minimum, maximum);

    int a = numbers(generator);
    int b = numbers(generator);

    switch (op) {
        case 0:
            correctAnswer = a + b;
            question = std::to_string(a) + " + " +
                       std::to_string(b) + " = ?";
            break;

        case 1:
            if (a < b)
                std::swap(a, b);

            correctAnswer = a - b;
            question = std::to_string(a) + " - " +
                       std::to_string(b) + " = ?";
            break;

        case 2:
            correctAnswer = a * b;
            question = std::to_string(a) + " * " +
                       std::to_string(b) + " = ?";
            break;
    }

    answers[0] = correctAnswer;

    int answerRange = 10;

    if (difficulty == Difficulty::Normal)
        answerRange = 30;

    if (difficulty == Difficulty::Hard)
        answerRange = 100;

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

std::string Arithmetic::getQuestion() const {
    return question;
}

std::array<int, 4> Arithmetic::getAnswers() const {
    return answers;
}

bool Arithmetic::checkAnswer(int answer) const {
    return answer == correctAnswer;
}