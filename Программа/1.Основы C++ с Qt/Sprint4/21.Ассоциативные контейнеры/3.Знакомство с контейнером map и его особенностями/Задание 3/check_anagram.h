#pragma once

#include <map>
#include <string>

inline std::map<char, int> CountChars(std::string word) {
  std::map<char, int> counter;
  for (char ch : word) {
    counter[ch]++;
  }
  return counter;
}

inline bool CheckAnagram(std::string word1, std::string word2) {
  std::map<char, int> first = CountChars(word1);
  std::map<char, int> second = CountChars(word2);

  return first == second;
}