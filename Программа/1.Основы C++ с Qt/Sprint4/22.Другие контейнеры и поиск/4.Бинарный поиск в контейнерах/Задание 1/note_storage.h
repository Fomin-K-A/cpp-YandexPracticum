#pragma once

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

using Note = std::string;

class NoteStorage {
public:
    using Iterator = std::vector<Note>::const_iterator;

    NoteStorage () = default;

    // Реализуйте этот метод.
    void AddNote(const int page, const Note& note) {
        notes_.push_back(note);
        pages_.push_back(page);
    }

    // Реализуйте этот метод.
    std::pair<Iterator, Iterator> SearchNotes(int page_from, int page_to) const {
        auto first = std::lower_bound(pages_.begin(), pages_.end(), page_from);
        auto second = std::upper_bound(pages_.begin(), pages_.end(), page_to);
        auto iter_first = std::distance(pages_.begin(), first);
        auto iter_second = std::distance(pages_.begin(), second);
        return { notes_.begin() + iter_first, notes_.begin()+iter_second};
    }

private:
    std::vector<Note> notes_;
    std::vector<int> pages_;
};