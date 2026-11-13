#pragma once

#include "BST.h"
#include "Pair.h"
#include <vector>
#include <stdexcept>

namespace lab {

template <typename K, typename V>
class IDictionary {
private:
    BST<Pair<K, V>> tree_;

public:
    IDictionary() = default;

    void Add(const K& key, const V& value) {
        tree_.Insert(Pair<K, V>(key, value));
    }

    bool ContainsKey(const K& key) const {
        Pair<K, V> dummy(key, V());
        return tree_.Search(dummy);
    }

    V Get(const K& key) const {
        Pair<K, V> dummy(key, V());
        if (!tree_.Search(dummy)) {
            throw std::out_of_range("Key not found");
        }
        
        V result;
        tree_.Traverse(lab::Order::LKP, [&](const Pair<K, V>& p) {
            if (p.key == key) {
                result = p.value;
            }
        });
        return result;
    }

    void Remove(const K& key) {
        Pair<K, V> dummy(key, V());
        tree_.Remove(dummy);
    }

    std::size_t Size() const {
        return tree_.Size();
    }

    void Clear() {
        tree_ = BST<Pair<K, V>>();
    }
    
    template <typename Func>
    void ForEach(Func visit) const {
        tree_.Traverse(lab::Order::LKP, visit);
    }
};

}