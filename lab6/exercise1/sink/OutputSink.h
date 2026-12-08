//
// Created by Ivan Nikolov on 8.12.26.
//

#ifndef LAB6_OUTPUTSINK_H
#define LAB6_OUTPUTSINK_H
#include <string>


class OutputSink {
public:
    virtual ~OutputSink() = default;

    virtual void write(const std::string &message) = 0;
};


#endif //LAB6_OUTPUTSINK_H
