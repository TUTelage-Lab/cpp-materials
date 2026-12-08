//
// Created by Ivan Nikolov on 8.12.26.
//

#ifndef LAB6_TIMECHECK_H
#define LAB6_TIMECHECK_H

#include "Check.h"

class TimeCheck : virtual public Check {
private:
    double elapsedMs;

public:
    TimeCheck(const std::string &name, double elapsedMs);

    double getElapsedMs() const override;
};


#endif //LAB6_TIMECHECK_H
