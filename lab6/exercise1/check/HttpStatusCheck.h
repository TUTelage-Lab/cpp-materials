#ifndef LAB6_HTTPSTATUSCHECK_H
#define LAB6_HTTPSTATUSCHECK_H

#include "TimeCheck.h"
#include "LoggedCheck.h"

class HttpStatusCheck : public TimeCheck, public LoggedCheck {
private:
    int expectedStatus;
    int actualStatus;

public:
    HttpStatusCheck(const std::string &name, int expectedStatus, int actualStatus,
                    double elapsedMs, OutputSink &output);

    bool run() const override;
};

#endif //LAB6_HTTPSTATUSCHECK_H
