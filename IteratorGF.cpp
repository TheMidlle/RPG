#include "IteratorGF.h"
#include "GameField.h"

void IteratorGF::advanceToNext() {
    while (y < field.getHeight()) {
        if (field.getUnit(x, y) != nullptr) {
            return;
        }
        x++;
        if (x >= field.getWidth()) {
            x = 0;
            y++;
        }
    }
    x = 0;
    y = field.getHeight();
}

IteratorGF::IteratorGF(GameField& f, int startX, int startY)
    : field(f), x(startX), y(startY)
{
    advanceToNext();
}

Unit& IteratorGF::operator*() const {
    return *field.getUnit(x, y);
}

Unit* IteratorGF::operator->() const {
    return field.getUnit(x, y);
}

IteratorGF& IteratorGF::operator++() {
    x++;
    if (x >= field.getWidth()) {
        x = 0;
        y++;
    }
    advanceToNext();
    return *this;
}

IteratorGF IteratorGF::operator++(int) {
    IteratorGF temp = *this;
    ++(*this);
    return temp;
}

bool IteratorGF::operator==(const IteratorGF& other) const {
    return &field == &other.field && x == other.x && y == other.y;
}

bool IteratorGF::operator!=(const IteratorGF& other) const {
    return !(*this == other);
}