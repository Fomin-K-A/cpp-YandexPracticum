#pragma once

#include <map>
#include <string>
#include <vector>

inline std::string FindWidespreadBird(const std::vector<std::string>& birds) {
  std::map<std::string, int> counter;
  for (const std::string& bird : birds) {
    ++counter[bird];
  }

  std::string best;
  int best_count = 0;
  for (const auto& [name, count] : counter) {
    if (count > best_count) {
      best_count = count;
      best = name;
    }
  }
  return best;
}