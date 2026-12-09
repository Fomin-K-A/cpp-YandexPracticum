#include <vector>
#include <cstdlib> 

#pragma once

template <typename K, typename V>
class SimpleMap {
 public:
  SimpleMap() = default;
  SimpleMap(std::vector<std::pair<K, V>> data) : map_(data) {};

  bool Contains(const K& key) {
    for (const auto& pair : map_) {
      if (key == pair.first) {
        return true;
      }
    }
    return false;
  }

  void Insert(const K& key, const V& value) {
    for (auto& pair : map_) {
      if (pair.first == key) {
        pair.second = value;
        return;
      }
    }

    map_.push_back({key, value});
  }

  void Delete(const K& key) {
    for (auto it = map_.begin(); it != map_.end(); ++it) {
      if (it->first == key) {
        map_.erase(it);
        return;
      }
    }
  }

  const V& operator[](const K& key) const {
    for (const auto& pair : map_) {
      if (pair.first == key) {
        return pair.second;
      }
    }
    std::abort();
  }

  V& operator[](const K& key) {
    for (auto& pair : map_) {
      if (pair.first == key) {
        return pair.second;
      }
    }
    std::abort();
  }

  size_t GetSize() { return map_.size(); }

 private:
  std::vector<std::pair<K, V>> map_;
};