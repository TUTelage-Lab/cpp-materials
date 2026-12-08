#ifndef LAB6_LOGGEDCHECK_H
#define LAB6_LOGGEDCHECK_H

#include "Check.h"
#include "../sink/OutputSink.h"

class LoggedCheck : virtual public Check {
private:
    OutputSink &output;

protected:
    void logResult(bool passed) const;

public:
    LoggedCheck(const std::string &name, OutputSink &output);
};

#endif //LAB6_LOGGEDCHECK_H
