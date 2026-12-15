#pragma once
#include <cstddef>
#include <iostream>
#include <memory>

#include "station.hpp"

class Selection {
public:
    Selection();

    Selection(const Selection &other);

    Selection(Selection &&other) noexcept;

    Selection &operator=(const Selection &other);

    Selection &operator=(Selection &&other) noexcept;

    ~Selection();

    void push_back(std::weak_ptr<Station> item);

    std::size_t size() const;

    std::size_t capacity() const;

    bool empty() const;

    std::size_t expired_count() const;

    const std::weak_ptr<Station> &operator[](std::size_t index) const;

private:
    std::unique_ptr<std::weak_ptr<Station>[]> data_;
    std::size_t size_;
    std::size_t capacity_;
};

std::ostream &operator<<(std::ostream &out, const Selection &selection);
