#pragma once
#include <cstddef>
#include <iterator>

class GameField;
class Unit;

class IteratorGF {
public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = Unit;
    using difference_type = std::ptrdiff_t;
    using pointer = Unit*;
    using reference = Unit&;

private:
    GameField& field;
    int x;
    int y;

    void advanceToNext();

public:
    IteratorGF(GameField& f, int startX, int startY);

    Unit& operator*() const;
    Unit* operator->() const;

    IteratorGF& operator++();
    IteratorGF operator++(int);

    bool operator==(const IteratorGF& other) const;
    bool operator!=(const IteratorGF& other) const;
};