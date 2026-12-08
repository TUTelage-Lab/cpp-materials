//
// Created by Ivan Nikolov on 8.12.26.
//

#include "ConsoleSink.h"

#include <iostream>
#include <ostream>

void ConsoleSink::write(const std::string &message) {
    std::cout << message << std::endl;
}
