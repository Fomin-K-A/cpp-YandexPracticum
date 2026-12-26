#pragma once
#include <vector>

// Реализуйте эту функцию.
inline std::vector<int> Merge(const std::vector<int>& arr1, const std::vector<int>& arr2) {
    size_t count1 = 0;
    size_t count2 = 0;
    size_t size_result = arr1.size() + arr2.size();
    std::vector<int> result(size_result);
    for (size_t i = 0; i < size_result; i++) {
        if (count1 >= arr1.size()) {
            result[i] = arr2[count2];
            count2++;
            continue;
        }
        if (count2 >= arr2.size()) {
            result[i] = arr1[count1];
            count1++;
            continue;
        }
        if (arr1[count1] < arr2[count2]) {
            result[i] = arr1[count1];
            count1++;
            continue;
        }
        result[i] = arr2[count2];
        count2++;
    }
    return result;
}

inline std::vector<int> MergeSort(std::vector<int> arr) {
    if (arr.size() <= 1) {
        return arr;
    }
    const size_t mid = arr.size() / 2;
    const std::vector<int> left_sorted = MergeSort({arr.begin(), arr.begin() + mid});
    const std::vector<int> right_sorted = MergeSort({arr.begin() + mid, arr.end()});

    return Merge(left_sorted, right_sorted);
}