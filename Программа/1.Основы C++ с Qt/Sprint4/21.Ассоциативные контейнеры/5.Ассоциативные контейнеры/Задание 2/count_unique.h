#pragma once

#include <set>
#include <vector>

template<typename T>
auto CountUniqueValues(const std::vector<T>& vec) {
    std::set<T> unique_elements;
    for (const auto& element : vec) {
        unique_elements.insert(element);
    }
    return unique_elements.size();
}