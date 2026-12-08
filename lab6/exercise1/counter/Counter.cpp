#include "Counter.h"

#include <ostream>
#include <stdexcept>

Counter::Counter(int value) : value(value) {
    if (value < 0) {
        throw std::invalid_argument("Counter must be non-negative");
    }
}

int Counter::getValue() const {
    return value;
}

Counter Counter::operator+(const Counter &other) const {
    return Counter(value + other.value);
}

Counter Counter::operator-(const Counter &other) const {
    return Counter(value - other.value);
}

Counter &Counter::operator=(const Counter &other) {
    value = other.value;
    return *this;
}

Counter &Counter::operator++() {
    ++value;
    return *this;
}

Counter Counter::operator++(int) {
    Counter old(*this);
    ++(*this);
    return old;
}

std::ostream &operator<<(std::ostream &out, const Counter &counter) {
    return out << counter.value;
}
