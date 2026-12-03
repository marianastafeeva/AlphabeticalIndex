#pragma once

#include "ISet.h"
#include "BST.h"

namespace lab {

template <typename T>
class BSTSet : public ISet<T> {
private:
    BST<T> tree_;

public:
    void Add(const T& value) override { tree_.Insert(value); }
    bool Contains(const T& value) const override { return tree_.Search(value); }
    void Remove(const T& value) override { tree_.Remove(value); }
    std::size_t Size() const override { return tree_.Size(); }
    bool IsEmpty() const override { return tree_.IsEmpty(); }
    void Clear() override { tree_ = BST<T>(); }

    template <typename Func>
    void ForEach(Func visit) const {
        tree_.Traverse(lab::Order::LKP, visit);
    }
};

}