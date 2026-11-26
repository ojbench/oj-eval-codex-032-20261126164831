#ifndef PYLIST_H
#define PYLIST_H

#include <cstddef>
#include <deque>
#include <memory>
#include <ostream>
#include <utility>

class pylist {
    // A null list pointer denotes an integer; list copies share their storage.
    std::shared_ptr<std::deque<pylist>> elements_;
    int integer_ = 0;

public:
    pylist() : elements_(std::make_shared<std::deque<pylist>>()) {}
    pylist(int value) : integer_(value) {}
    pylist(const pylist &) = default;

    // Copy first: the source may be an element owned by this very list.
    pylist &operator=(pylist other) {
        elements_.swap(other.elements_);
        std::swap(integer_, other.integer_);
        return *this;
    }

    operator int() const { return integer_; }

    void append(const pylist &value) { elements_->push_back(value); }

    pylist pop() {
        pylist result = elements_->back();
        elements_->pop_back();
        return result;
    }

    pylist &operator[](std::size_t index) { return (*elements_)[index]; }
    const pylist &operator[](std::size_t index) const {
        return (*elements_)[index];
    }

    friend std::ostream &operator<<(std::ostream &out, const pylist &value) {
        if (!value.elements_) return out << value.integer_;
        out << '[';
        bool first = true;
        for (const pylist &element : *value.elements_) {
            if (!first) out << ", ";
            first = false;
            out << element;
        }
        return out << ']';
    }
};

#endif // PYLIST_H
