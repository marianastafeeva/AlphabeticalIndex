#pragma once

#include "BST.h"
#include <vector>

namespace lab {

template <typename T>
class ISet {
private:
    BST<T> tree_;

public:
    ISet() = default;

    void Add(const T& value) {
        tree_.Insert(value);
    }

    bool Contains(const T& value) const {
        return tree_.Search(value);
    }

    void Remove(const T& value) {
        tree_.Remove(value);
    }

    std::size_t Size() const {
        return tree_.Size();
    }

    bool IsEmpty() const {
        return tree_.IsEmpty();
    }

    void Clear() {
        tree_ = BST<T>();
    }
    
    template <typename Func>
    void ForEach(Func visit) const {
        tree_.Traverse(lab::Order::LKP, visit);
    }
};

}