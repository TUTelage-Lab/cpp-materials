#include "HttpStatusCheck.h"

#include <stdexcept>

HttpStatusCheck::HttpStatusCheck(const std::string &name, int expectedStatus, int actualStatus,
                               double elapsedMs, OutputSink &output)
    : Check(name), TimeCheck(name, elapsedMs), LoggedCheck(name, output),
      expectedStatus(expectedStatus), actualStatus(actualStatus) {
    if (expectedStatus < 100 || expectedStatus > 599 || actualStatus < 100 || actualStatus > 599) {
        throw std::invalid_argument("HTTP status must be between 100 and 599");
    }
}

bool HttpStatusCheck::run() const {
    bool passed = expectedStatus == actualStatus;
    logResult(passed);
    return passed;
}
