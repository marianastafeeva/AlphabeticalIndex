#pragma once

#include "Pair.h"
#include "DynamicArray.h"
#include <cstddef>
#include <stdexcept>
#include <utility>

namespace lab {

template <typename K, typename V>
class SortedArrayDictionary {
private:
    DynamicArray<Pair<K, V>> data_;

    // Индекс первого элемента, ключ которого >= key (аналог std::lower_bound)
    std::size_t LowerBound(const K& key) const {
        std::size_t lo = 0;
        std::size_t hi = data_.size();
        while (lo < hi) {
            std::size_t mid = lo + (hi - lo) / 2;
            if (data_[mid].key < key) {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        return lo;
    }

    // Лежит ли ключ key в позиции pos (равенство через <, чтобы K требовал только оператор <)
    bool IsKeyAt(std::size_t pos, const K& key) const {
        return pos < data_.size() && !(key < data_[pos].key);
    }

public:
    void Add(const K& key, const V& value) {
        std::size_t pos = LowerBound(key);

        if (IsKeyAt(pos, key)) {
            data_[pos].value = value;
            return;
        }

        Pair<K, V> p(key, value);
        data_.push_back(p);                            // расширяем массив на один элемент
        for (std::size_t i = data_.size() - 1; i > pos; --i) {
            data_[i] = std::move(data_[i - 1]);        // сдвигаем хвост вправо
        }
        data_[pos] = std::move(p);
    }

    bool ContainsKey(const K& key) const {
        return IsKeyAt(LowerBound(key), key);
    }

    V Get(const K& key) const {
        std::size_t pos = LowerBound(key);
        if (IsKeyAt(pos, key)) {
            return data_[pos].value;
        }
        throw std::out_of_range("Key not found");
    }

    std::size_t Size() const {
        return data_.size();
    }

    void Remove(const K& key) {
        std::size_t pos = LowerBound(key);
        if (!IsKeyAt(pos, key)) return;

        for (std::size_t i = pos; i + 1 < data_.size(); ++i) {
            data_[i] = std::move(data_[i + 1]);        // сдвигаем хвост влево
        }
        data_.pop_back();
    }
};

}