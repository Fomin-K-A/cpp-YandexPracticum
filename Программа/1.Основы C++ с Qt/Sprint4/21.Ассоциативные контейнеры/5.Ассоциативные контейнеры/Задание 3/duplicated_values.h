#pragma once

#include <set>
#include <vector>

template<typename T>
std::vector<T> FindDuplicates(const std::vector<T>& vec) {
    std::set<T> seen;         
    std::set<T> duplicates;   

    for (const auto& element : vec) {
        if (seen.count(element)) {
            duplicates.insert(element);
        }
        else {
            seen.insert(element);
        }
    }

    return std::vector<T>(duplicates.begin(), duplicates.end());
}