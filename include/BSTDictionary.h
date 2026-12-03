#pragma once

#include "IDictionary.h"
#include "BST.h"
#include "Pair.h"
#include <stdexcept>

namespace lab {

template <typename K, typename V>
class BSTDictionary : public IDictionary<K, V> {
private:
    BST<Pair<K, V>> tree_;

public:
    void Add(const K& key, const V& value) override {
        tree_.Insert(Pair<K, V>(key, value));
    }

    bool ContainsKey(const K& key) const override {
        Pair<K, V> dummy(key, V());
        return tree_.Search(dummy);
    }

    V Get(const K& key) const override {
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

    void Remove(const K& key) override {
        Pair<K, V> dummy(key, V());
        tree_.Remove(dummy);
    }

    std::size_t Size() const override { return tree_.Size(); }
    void Clear() override { tree_ = BST<Pair<K, V>>(); }
    
    template <typename Func>
    void ForEach(Func visit) const { tree_.Traverse(lab::Order::LKP, visit); }
};

}