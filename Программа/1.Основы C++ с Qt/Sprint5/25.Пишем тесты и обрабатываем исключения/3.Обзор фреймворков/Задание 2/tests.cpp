#include "rational.h"
#include "practicum_tests.h"

#include <cmath>

const double DELTA = 0.000001;

PRAC_TEST(CONSTRUCTOR_POSITIVE) {
    Rational number{ 4, 7 };

    PracCheck(number.GetNumerator() == 4, "Проверка: числитель равен 4");
    PracCheck(number.GetDenominator() == 7, "Проверка: знаменатель равен 7");
}

PRAC_TEST(CONSTRUCTOR_NEGATIVE_NUM) {
    Rational number{ -4, 7 };

    PracCheck(number.GetNumerator() == -4, "Проверка: числитель отрицательный");
    PracCheck(number.GetDenominator() == 7, "Проверка: знаменатель положительный");
}

PRAC_TEST(CONSTRUCTOR_NEGATIVE_DEN) {
    Rational number{ 4, -7 };

    PracCheck(number.GetNumerator() == -4, "Проверка: знак перенесён в числитель");
    PracCheck(number.GetDenominator() == 7, "Проверка: знаменатель стал положительным");
}

PRAC_TEST(CONSTRUCTOR_NEGATIVE_NUM_AND_DEN) {
    Rational number{ -4, -7 };

    PracCheck(number.GetNumerator() == 4, "Проверка: числитель стал положительным");
    PracCheck(number.GetDenominator() == 7, "Проверка: знаменатель стал положительным");
}

PRAC_TEST(CONSTRUCTOR_REDUCTION) {
    Rational number{ 6, 9 };

    PracCheck(number.GetNumerator() == 2, "Проверка: сокращение числителя правильной дроби");
    PracCheck(number.GetDenominator() == 3, "Проверка: сокращение знаменателя правильной дроби");
}

PRAC_TEST(CONSTRUCTOR_REDUCTION_IMPROPER) {
    Rational number{ 15, 9 };

    PracCheck(number.GetNumerator() == 5, "Проверка: сокращение числителя неправильной дроби");
    PracCheck(number.GetDenominator() == 3, "Проверка: сокращение знаменателя неправильной дроби");
}

PRAC_TEST(TO_DOUBLE_ONE) {
    Rational number{ 5, 5 };

    PracCheck(std::abs(static_cast<double>(number) - 1.0) < DELTA,
        "Проверка: результат равен единице");
}

PRAC_TEST(TO_DOUBLE_MINUS_ONE) {
    Rational number{ -5, 5 };

    PracCheck(std::abs(static_cast<double>(number) - (-1.0)) < DELTA,
        "Проверка: результат равен минус единице");
}

PRAC_TEST(TO_DOUBLE_INTEGER) {
    Rational number{ 12, 3 };

    PracCheck(std::abs(static_cast<double>(number) - 4.0) < DELTA,
        "Проверка: положительный целочисленный результат");
}

PRAC_TEST(TO_DOUBLE_NEGATIVE_INTEGER) {
    Rational number{ -12, 3 };

    PracCheck(std::abs(static_cast<double>(number) - (-4.0)) < DELTA,
        "Проверка: отрицательный целочисленный результат");
}

PRAC_TEST(TO_DOUBLE_FRACTIONAL) {
    Rational number{ 3, 4 };

    PracCheck(std::abs(static_cast<double>(number) - 0.75) < DELTA,
        "Проверка: дробный результат");
}

PRAC_TEST(TO_DOUBLE_FRACTIONAL_LONG) {
    Rational number{ 123456789, 1000000000 };

    PracCheck(std::abs(static_cast<double>(number) - 0.123456789) < DELTA,
        "Проверка: дробный результат с большим количеством знаков после точки");
}

PRAC_TEST(TO_DOUBLE_FRACTIONAL_IN_PERIOD) {
    Rational number{ 1, 3 };

    PracCheck(std::abs(static_cast<double>(number) - 1.0 / 3.0) < DELTA,
        "Проверка: бесконечная периодическая дробь");
}