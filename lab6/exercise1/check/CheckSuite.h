#ifndef LAB6_CHECKSUITE_H
#define LAB6_CHECKSUITE_H

#include "Check.h"
#include "../counter/Counter.h"
#include "../samples/CSamples.h"

class CheckSuite {
private:
    static constexpr int capacity = 8;
    Check *checks[capacity]{};
    int count{};
    CSamples<double, capacity> durations;

public:
    CheckSuite() = default;

    void add(Check &check);

    void add(Check *const checks[], int count);

    Check &at(int index);

    const Check &at(int index) const;

    int getCount() const;

    Counter run();

    const CSamples<double, capacity> &getDurations() const;
};

#endif //LAB6_CHECKSUITE_H
