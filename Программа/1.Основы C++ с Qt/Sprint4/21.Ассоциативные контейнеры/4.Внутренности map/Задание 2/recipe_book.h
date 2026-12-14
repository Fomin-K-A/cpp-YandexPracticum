#pragma once

#include <iostream>
#include <map>
#include <optional>
#include <vector>

class RecipeBook {
 public:
  RecipeBook() = default;
  RecipeBook(std::map<std::string, std::map<std::string, int>> data)
      : recipes_(data) {};

  bool AddRecipe(const std::string& name,
                 const std::map<std::string, int>& ingredients) {
    return recipes_.insert({name, ingredients}).second;
  }
  bool DropRecipe(const std::string& name) { return recipes_.erase(name); }
  std::vector<std::string> GetAllRecipes() const {
    std::vector<std::string> result;
    for (auto iter = recipes_.begin(); iter != recipes_.end(); iter++) {
      result.push_back(iter->first);
    }
    return result;
  }
  std::optional<std::map<std::string, int>> GetRecipe(std::string name) {
    auto iter = recipes_.find(name);
    if (iter == recipes_.end()) {
      return std::nullopt;
    }
    return iter->second;
  }
  std::vector<std::string> FindByIngredient(const std::string ingredient)
  {
    std::vector<std::string> result;

    for (const auto& [name, ingredients] : recipes_) {
      if (ingredients.find(ingredient) != ingredients.end()) {
        result.push_back(name);
      }
    }
    return result;
  }

 private:
  std::map<std::string, std::map<std::string, int>> recipes_;
};