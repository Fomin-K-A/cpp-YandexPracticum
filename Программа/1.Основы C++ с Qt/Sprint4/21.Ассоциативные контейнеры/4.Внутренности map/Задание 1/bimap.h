#pragma once

#include <iostream>
#include <map>
#include <optional>

template <typename K, typename V>
class BiMap {
 public:
  BiMap() = default;
  BiMap(const std::map<K, V>& input_map) : forward_(input_map) {
    for (const auto& [key, value] : input_map) {
      backward_[value] = key;
    }
  }
  void Insert(const std::pair<K, V>& item) {
    forward_[item.first] = item.second;
    backward_[item.second] = item.first;
  }
  std::optional<V> GetByKey(const K& key) { 
    auto iter = forward_.find(key);
    if (iter != forward_.end()) {
      return iter->second;
    }
    return std::nullopt;
  }
  std::optional<K> GetByValue(const V& value) {
    auto iter = backward_.find(value);
    if (iter != backward_.end()) {
      return iter->second;
    }
    return std::nullopt;
  }

 private:
  std::map<K, V> forward_;
  std::map<V, K> backward_;
};