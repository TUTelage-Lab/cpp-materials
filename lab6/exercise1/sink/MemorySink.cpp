//
// Created by Ivan Nikolov on 8.12.26.
//

#include "MemorySink.h"

void MemorySink::write(const std::string &message) {
    this->messages.push_back(message);
}

const std::vector<std::string> &MemorySink::getMessages() const {
    return this->messages;
}
