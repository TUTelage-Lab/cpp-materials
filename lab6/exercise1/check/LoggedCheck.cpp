#include "LoggedCheck.h"

LoggedCheck::LoggedCheck(const std::string &name, OutputSink &output)
    : Check(name), output(output) {
}

void LoggedCheck::logResult(bool passed) const {
    output.write(getName() + (passed ? ": PASS" : ": FAIL"));
}
