#pragma once

#include <optional>
#include <vector>

struct MaxCell {
  size_t pos;
  int num;
};

class Robot {
public:
  explicit Robot(size_t max_cells) {
    line_.resize(max_cells);
    current_it_ = line_.begin();
  }

  void GoRight(size_t n_pos) {
    auto new_pos = current_it_ + n_pos;
    if (new_pos <= line_.end() - 1) {
      current_it_ = new_pos;
    }
  }

  void GoLeft(size_t n_pos) {
    auto new_pos = current_it_ - n_pos;
    if (new_pos >= line_.begin()) {
      current_it_ = new_pos;
    }
  }

  void SetPos(size_t start) {
    auto new_pos = line_.begin() + start;
    if (new_pos >= line_.begin() && new_pos <= line_.end() - 1) {
      current_it_ = new_pos;
    }
  }

  void PutBalls(int num) {
    *current_it_ += num;
  }

  // Нужно возвратить std::nullopt, если вектор пуст.
  std::optional<MaxCell> CalculateMaxValue() const {
    if (line_.empty()) {
      return std::nullopt;
    }
    MaxCell max = {0, 0};
    for (auto it = line_.begin(); it != line_.end(); ++it) {

      if (*it > max.num) {
        size_t index = it - line_.begin();

        max.pos = index;
        max.num = *it;
      }
    }

    return max;
  }

private:
  std::vector<int> line_{};
  std::vector<int>::iterator current_it_{};
};