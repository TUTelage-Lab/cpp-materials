//
// Created by Ivan Nikolov on 8.12.26.
//

#ifndef LAB6_CONSOLESINK_H
#define LAB6_CONSOLESINK_H
#include "OutputSink.h"


class ConsoleSink : public OutputSink {
public:
    void write(const std::string &message) override;
};


#endif //LAB6_CONSOLESINK_H
