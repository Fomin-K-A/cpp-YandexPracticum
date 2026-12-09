#pragma once

#include <cstdint>
#include <map>
#include <optional>
#include <string>

class PhoneBook {
 public:
  PhoneBook(const std::map<std::string, uint64_t> data) : data_(data) {};
  bool AddName(const std::string& name, const uint64_t number) {
    if (data_.contains(name)) {
      return false;
    }
    data_.insert({name, number});
    return true;
  }
  bool ChangeNumber(const std::string& name, const uint64_t number) {
    auto iter = data_.find(name);
    if (iter == data_.end()) {
      return false;
    }
    iter->second = number;
    return true;
  }
  std::optional<uint64_t> GetNumber(const std::string& name) {
    auto iter = data_.find(name);
    if (iter == data_.end()) {
      return std::nullopt;
    }
    return iter->second;
  }

 private:
  std::map<std::string, uint64_t> data_;
};