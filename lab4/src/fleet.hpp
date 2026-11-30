#pragma once
#include <cstddef>

#include "transport.hpp"

class Fleet {
public:
    Fleet();

    Fleet(const Fleet &other);

    Fleet(Fleet &&other) noexcept;

    Fleet &operator=(const Fleet &other);

    Fleet &operator=(Fleet &&other) noexcept;

    ~Fleet();

    void swap(Fleet &other) noexcept;

    bool add(Transport *t);

    bool remove(std::size_t index);

    void clear();

    std::size_t size() const;

    bool empty() const;

    Transport *operator[](std::size_t index);

    const Transport *operator[](std::size_t index) const;

    double total_metric() const;

    const Transport *find_max() const;

private:
    void grow();

    Transport **data_;
    std::size_t size_;
    std::size_t capacity_;
};
