#pragma once

#include <cstddef>

namespace lab {

template <typename K, typename V>
class IDictionary {
public:
    virtual ~IDictionary() = default;

    virtual void Add(const K& key, const V& value) = 0;
    virtual bool ContainsKey(const K& key) const = 0;
    virtual V Get(const K& key) const = 0;
    virtual void Remove(const K& key) = 0;
    virtual std::size_t Size() const = 0;
    virtual void Clear() = 0;
};

}