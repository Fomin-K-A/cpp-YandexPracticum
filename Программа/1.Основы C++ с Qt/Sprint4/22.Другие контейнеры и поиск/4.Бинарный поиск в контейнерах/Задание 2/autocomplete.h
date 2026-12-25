#pragma once

#include <set>
#include <string>

class AutocompleteEngine {
private:
    using Storage = std::set<std::string>;

public:
    using It = Storage::const_iterator;

public:
    AutocompleteEngine() {}

    void AddName(const std::string& name) {
        names_.insert(name);
    }

    std::pair<It, It> Autocomplete(const std::string& input, size_t max_names) const {
        auto first_iter = names_.lower_bound(input);
        auto second_iter = first_iter;
        size_t n = 0;
        while (second_iter != names_.end() &&
            second_iter->starts_with(input) &&
            n < max_names) {
            second_iter++;
            n++;
        }
        return { first_iter,second_iter };
    }

private:
    Storage names_;
};