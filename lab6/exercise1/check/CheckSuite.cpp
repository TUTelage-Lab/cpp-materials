#include "CheckSuite.h"

#include <stdexcept>

void CheckSuite::add(Check &check) {
    if (count == capacity) {
        throw std::overflow_error("Check suite capacity exceeded");
    }
    checks[count++] = &check;
}

void CheckSuite::add(Check *const checks[], int count) {
    if (count < 0 || (count > 0 && checks == nullptr)) {
        throw std::invalid_argument("Invalid check array");
    }
    if (count > capacity - this->count) {
        throw std::overflow_error("Check suite capacity exceeded");
    }
    for (int i = 0; i < count; i++) {
        if (checks[i] == nullptr) {
            throw std::invalid_argument("Check must not be null");
        }
    }
    for (int i = 0; i < count; i++) {
        add(*checks[i]);
    }
}

Check &CheckSuite::at(int index) {
    if (index < 0 || index >= count) {
        throw std::out_of_range("Invalid check index");
    }
    return *checks[index];
}

const Check &CheckSuite::at(int index) const {
    if (index < 0 || index >= count) {
        throw std::out_of_range("Invalid check index");
    }
    return *checks[index];
}

int CheckSuite::getCount() const {
    return count;
}

Counter CheckSuite::run() {
    durations.clear();
    Counter passed = {};
    for (int i = 0; i < count; i++) {
        if (checks[i]->run()) {
            ++passed;
        }
        durations.add(checks[i]->getElapsedMs());
    }
    return passed;
}

const CSamples<double, 8> &CheckSuite::getDurations() const {
    return durations;
}
