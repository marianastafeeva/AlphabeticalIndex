#pragma once

namespace lab {

template <typename K, typename V>
struct Pair {
    K key;
    V value;

    Pair() : key(), value() {}
    Pair(const K& k, const V& v) : key(k), value(v) {}

    bool operator<(const Pair& other) const {
        return key < other.key;
    }
    
    bool operator>(const Pair& other) const {
        return key > other.key;
    }
    
    bool operator==(const Pair& other) const {
        return key == other.key;
    }

    bool operator!=(const Pair& other) const {
        return key != other.key;
    }
};

}