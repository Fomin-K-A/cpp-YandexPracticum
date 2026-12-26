#pragma once
#include <vector>

template<class T>
struct Tree {
    T value;
    std::vector<Tree> sibs{};
};

template<class T>
T SumTree(const Tree<T>& tree) {
    T sum = tree.value;

    for (const auto& child : tree.sibs) {
        sum += SumTree(child);
    }

    return sum;
}