#pragma once

#include <ostream>
#include <vector>

struct Point {
  std::size_t x;
  std::size_t y;
};

inline Point operator+(Point lhs, Point rhs) {
  return {lhs.x + rhs.x, lhs.y + rhs.y};
}

inline Point operator-(Point lhs, Point rhs) {
  return {lhs.x - rhs.x, lhs.y - rhs.y};
}

class Robot {
 public:
  explicit Robot(std::size_t columns, std::size_t rows)
      : field_(columns), rows_(rows) {
    for (auto& column : field_) {
      column.resize(rows, 0);
    }
  }

  void GoDown(std::size_t dist) {
    if (!field_.empty() && dist < rows_ - current_point_.y) {
      current_point_.y += dist;
    }
  }

  void GoUp(std::size_t dist) {
    if (dist <= current_point_.y) {
      current_point_.y -= dist;
    }
  }

  void GoRight(std::size_t dist) {
    if (rows_ > 0 && dist < field_.size() - current_point_.x) {
      current_point_.x += dist;
    }
  }

  void GoLeft(std::size_t dist) {
    if (dist <= current_point_.x) {
      current_point_.x -= dist;
    }
  }

  void PutBalls(int num) {
    if (!field_.empty() && rows_ > 0) {
      field_[current_point_.x][current_point_.y] += num;
    }
  }

  void PrintField(std::ostream& out) {
    for (std::size_t y = 0; y < rows_; ++y) {
      for (std::size_t x = 0; x < field_.size(); ++x) {
        const bool has_robot = (x == current_point_.x && y == current_point_.y);
        const int balls = field_[x][y];
        out << (has_robot ? '[' : ' ');
        if (balls >= 0 && balls < 10) {
          out << '0';
        }
        out << balls << (has_robot ? ']' : ' ');
      }
      out << '\n';
    }
  }

  Point GetCurrentPos() const { return current_point_; }

 private:
  std::vector<std::vector<int>> field_;
  std::size_t rows_;
  Point current_point_ = {0, 0};
};
