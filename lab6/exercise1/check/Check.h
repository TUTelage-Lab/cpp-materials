//
// Created by Ivan Nikolov on 8.12.26.
//

#ifndef LAB6_CHECK_H
#define LAB6_CHECK_H
#include <string>


class Check {
private:
    std::string name;

public:
    explicit Check(const std::string &name) : name(name) {
    };

    virtual ~Check() = default;

    const std::string &getName() const;

    virtual bool run() const = 0;

    virtual double getElapsedMs() const = 0;
};


#endif //LAB6_CHECK_H
