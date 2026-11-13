#pragma once

#include "BST.h"
#include <functional>

namespace lab {

template <typename T>
template <typename U>
BST<U> BST<T>::Map(std::function<U(const T&)> f) const {
    BST<U> result;
    mapImpl(root_, result, f);
    return result;
}

template <typename T>
template <typename U>
void BST<T>::mapImpl(Node<T>* node, BST<U>& result, std::function<U(const T&)> f) const {
    if (node != nullptr) {
        result.Insert(f(node->value));
        mapImpl(node->left, result, f);
        mapImpl(node->right, result, f);
    }
}

template <typename T>
BST<T> BST<T>::Where(std::function<bool(const T&)> p) const {
    BST<T> result;
    whereImpl(root_, result, p);
    return result;
}

template <typename T>
void BST<T>::whereImpl(Node<T>* node, BST<T>& result, std::function<bool(const T&)> p) const {
    if (node != nullptr) {
        if (p(node->value)) {
            result.Insert(node->value);
        }
        whereImpl(node->left, result, p);
        whereImpl(node->right, result, p);
    }
}

template <typename T>
template <typename U>
U BST<T>::Reduce(std::function<U(const U&, const T&)> f, const U& init) const {
    return reduceImpl(root_, f, init);
}

template <typename T>
template <typename U>
U BST<T>::reduceImpl(Node<T>* node, std::function<U(const U&, const T&)> f, const U& init) const {
    if (node == nullptr) {
        return init;
    }
    U leftResult = reduceImpl(node->left, f, init);
    U currentResult = f(leftResult, node->value);
    return reduceImpl(node->right, f, currentResult);
}

}