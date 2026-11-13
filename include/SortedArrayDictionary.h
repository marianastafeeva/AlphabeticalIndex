#pragma once

#include "Pair.h"
#include <vector>
#include <algorithm>
#include <stdexcept>

namespace lab {

template <typename K, typename V>
class SortedArrayDictionary {
private:
    std::vector<Pair<K, V>> data_;

public:
    void Add(const K& key, const V& value) {
        Pair<K, V> p(key, value);
        
        auto it = std::lower_bound(data_.begin(), data_.end(), p);
        
        if (it != data_.end() && it->key == key) {
            it->value = value;
        } else {
            data_.insert(it, p);
        }
    }

    bool ContainsKey(const K& key) const {
        Pair<K, V> dummy(key, V());
        return std::binary_search(data_.begin(), data_.end(), dummy);
    }

    V Get(const K& key) const {
        Pair<K, V> dummy(key, V());
        auto it = std::lower_bound(data_.begin(), data_.end(), dummy);
        
        if (it != data_.end() && it->key == key) {
            return it->value;
        }
        throw std::out_of_range("Key not found");
    }

    std::size_t Size() const {
        return data_.size();
    }
    
    void Remove(const K& key) {
        Pair<K, V> dummy(key, V());
        auto it = std::lower_bound(data_.begin(), data_.end(), dummy);
        
        if (it != data_.end() && it->key == key) {
            data_.erase(it);
        }
    }
};

}