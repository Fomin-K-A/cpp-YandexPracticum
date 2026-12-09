#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <utility>

#include "simple_map.h"

class PhoneBook {
 public:
  PhoneBook(std::vector<std::pair<std::string, uint64_t>> data)
      : map_(std::move(data)) {}

  bool AddName(const std::string& name, const uint64_t& number) {
    if (map_.Contains(name)) {
      return false;
    }

    map_.Insert(name, number);
    return true;
  }

  bool DeleteName(const std::string& name) {
    if (!map_.Contains(name)) {
      return false;
    }

    map_.Delete(name);
    return true;
  }

  bool ChangeNumber(const std::string& name, const uint64_t& number) {
    if (!map_.Contains(name)) {
      return false;
    }

    map_[name] = number;
    return true;
  }

  std::optional<uint64_t> GetNumber(const std::string& name) const {
    if (!map_.Contains(name)) {
      return std::nullopt;
    }

    return map_[name];
  }

 private:
  SimpleMap<std::string, uint64_t> map_;
};