//
// Created by Ivan Nikolov on 8.12.26.
//

#ifndef LAB6_CSAMPLES_H
#define LAB6_CSAMPLES_H

#include <stdexcept>

template<class T, int Size>
class CSamples {
    static_assert(Size > 0, "Size must be greater than 0");

private:
    T values[Size];
    int count{};

public:
    CSamples() = default;

    CSamples(const T [], int);

    void add(const T &value);

    void clear();

    int getCount() const;

    T max() const;

    T min() const;

    double average() const;
};

template<class T, int Size>
CSamples<T, Size>::CSamples(const T values[], int count) {
    if (count < 0 || (count > 0 && values == nullptr)) {
        throw std::invalid_argument("Invalid input array");
    }
    this->count = count < Size ? count : Size;
    for (int i = 0; i < this->count; i++) {
        this->values[i] = values[i];
    }
}

template<class T, int Size>
void CSamples<T, Size>::add(const T &value) {
    if (this->count == Size) {
        throw std::overflow_error("Array capacity exceeded");
    }
    this->values[this->count] = value;
    this->count++;
}

template<class T, int Size>
void CSamples<T, Size>::clear() {
    this->count = 0;
}

template<class T, int Size>
int CSamples<T, Size>::getCount() const {
    return this->count;
}

template<class T, int Size>
T CSamples<T, Size>::max() const {
    if (this->count == 0) {
        throw std::logic_error("No elements");
    }
    T max = values[0];
    for (int i = 1; i < this->count; i++) {
        if (this->values[i] > max) {
            max = this->values[i];
        }
    }
    return max;
}

template<class T, int Size>
T CSamples<T, Size>::min() const {
    if (this->count == 0) {
        throw std::logic_error("No elements");
    }
    T min = values[0];
    for (int i = 1; i < this->count; i++) {
        if (this->values[i] < min) {
            min = this->values[i];
        }
    }
    return min;
}

template<class T, int Size>
double CSamples<T, Size>::average() const {
    if (this->count == 0) {
        throw std::logic_error("No elements");
    }
    double sum = 0;
    for (int i = 0; i < this->count; i++) {
        sum += values[i];
    }
    return sum / this->count;
}


#endif //LAB6_CSAMPLES_H
