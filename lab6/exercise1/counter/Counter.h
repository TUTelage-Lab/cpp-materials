#ifndef LAB6_COUNTER_H
#define LAB6_COUNTER_H

#include <iostream>

class Counter {
private:
    int value{};

public:
    Counter() = default;

    explicit Counter(int value);

    Counter(const Counter &other) = default;

    int getValue() const;

    Counter operator+(const Counter &other) const;

    Counter operator-(const Counter &other) const;

    Counter &operator=(const Counter &other);

    Counter &operator++();

    Counter operator++(int);

    friend std::ostream &operator<<(std::ostream &out, const Counter &counter);
};

#endif //LAB6_COUNTER_H
