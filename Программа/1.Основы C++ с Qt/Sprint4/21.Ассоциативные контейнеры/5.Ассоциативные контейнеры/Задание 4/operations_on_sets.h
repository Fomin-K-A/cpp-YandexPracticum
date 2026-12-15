#pragma once

#include <set>

template<typename T>
std::set<T> Intersection(std::set<T> first, std::set<T> second) {
	std::set<T> result;
	for (auto& tmp : first) {
		if (second.count(tmp)) {
			result.insert(tmp);
		}
	}

	return result;
}

template<typename T>
std::set<T> Union(std::set<T> first, std::set<T> second) {
	for (auto& tmp : first) {
		second.insert(tmp);
	}
	return second;
}

template<typename T>
std::set<T> Difference(std::set<T> first, std::set<T> second) {
	std::set<T> result;
	for (auto& tmp : first) {
		if (!second.count(tmp)) {
			result.insert(tmp);
		}
	}

	return result;
}