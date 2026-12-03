#pragma once

#include <cstddef>

namespace lab {

template <typename T>
class ISet {
public:
    virtual ~ISet() = default;

    virtual void Add(const T& value) = 0;
    virtual bool Contains(const T& value) const = 0;
    virtual void Remove(const T& value) = 0;
    virtual std::size_t Size() const = 0;
    virtual bool IsEmpty() const = 0;
    virtual void Clear() = 0;
};

}