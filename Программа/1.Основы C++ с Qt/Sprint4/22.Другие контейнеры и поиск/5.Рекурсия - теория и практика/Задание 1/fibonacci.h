#pragma once
#include <utility>

// Реализуйте эту функцию.
inline std::pair<int, int> FibonacciRec(int n) {
    if (n == 1) {
        return {1,0};
    }
    auto [first,second] = FibonacciRec(n - 1);
    return { first + second,first };
}

inline int Fibonacci(int n) {
    if (n == 0) {
        return 0;
    }
    return FibonacciRec(n).first;
}