//
// Created by Ivan Nikolov on 8.12.26.
//

#include "TimeCheck.h"

#include <cmath>
#include <stdexcept>

TimeCheck::TimeCheck(const std::string &name, double elapsedMs)
    : Check(name), elapsedMs(elapsedMs) {
    if (!std::isfinite(elapsedMs) || elapsedMs < 0) {
        throw std::invalid_argument("Elapsed time must be finite and non-negative");
    }
}

double TimeCheck::getElapsedMs() const {
    return elapsedMs;
}
