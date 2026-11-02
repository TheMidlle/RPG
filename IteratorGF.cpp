#include "IteratorGF.h"


void IteratorGF::findNext() {

    while (y < field.getHeight()){

        x++;
        if (x >= field.getWidth()){
            x = 0;
            y++;
        }

        if (y >= field.getHeight()) {
            break;
        }

        if (field.getUnit(x,y) != nullptr) {
            return;
        }
    }
    x = 0;
    y = field.getHeight();
}

IteratorGF::IteratorGF(GameField& f, size_t startX, size_t startY)
    : field(f), x(startX), y(startY)
{
    if (y < f.getHeight() && x < f.getWidth() && f.getUnit(startX, startY) == nullptr) {
        findNext();
    }
}

IteratorGF& IteratorGF::operator++() {
    findNext();
    return *this;
}

Unit& IteratorGF::operator*() const{
    return *field.getUnit(x,y);
}

bool IteratorGF::operator==(const IteratorGF& other) const{
    return &field == &other.field and x == other.x and y == other.y;
}