//
// Created by Ivan Nikolov on 8.12.26.
//

#ifndef LAB6_MEMORYSINK_H
#define LAB6_MEMORYSINK_H
#include "OutputSink.h"
#include <vector>

class MemorySink : public OutputSink {
private:
    std::vector<std::string> messages;

public:
    void write(const std::string &message) override;

    const std::vector<std::string> &getMessages() const;
};


#endif //LAB6_MEMORYSINK_H
