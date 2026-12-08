//
// Created by Ivan Nikolov on 8.12.26.
//

#ifndef LAB6_CONFIGENTRY_H
#define LAB6_CONFIGENTRY_H

#include <iostream>

template<typename Key, typename Value>
class ConfigEntry {
private:
    Key key;
    Value value;

public:
    ConfigEntry(const Key &key, const Value &value);

    void show() const;

    const Key &getKey() const;

    const Value &getValue() const;
};

template<typename Key, typename Value>
ConfigEntry<Key, Value>::ConfigEntry(const Key &key, const Value &value) : key(key), value(value) {
}

template<typename Key, typename Value>
void ConfigEntry<Key, Value>::show() const {
    std::cout << key << " = " << value << std::endl;
}

template<typename Key, typename Value>
const Key &ConfigEntry<Key, Value>::getKey() const {
    return key;
}

template<typename Key, typename Value>
const Value &ConfigEntry<Key, Value>::getValue() const {
    return value;
}


#endif //LAB6_CONFIGENTRY_H
