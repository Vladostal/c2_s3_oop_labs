#include <stdexcept>
#include <utility>

#include "fleet.hpp"

Fleet::Fleet() : data_(nullptr), size_(0), capacity_(0) {
}

Fleet::Fleet(const Fleet &other) : data_(nullptr), size_(other.size_), capacity_(other.capacity_) {
    if (capacity_ == 0) {
        return;
    }
    data_ = new Transport *[capacity_];
    for (std::size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i]->clone();
    }
}

Fleet::Fleet(Fleet &&other) noexcept : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

Fleet &Fleet::operator=(const Fleet &other) {
    if (this != &other) {
        Fleet tmp(other);
        swap(tmp);
    }
    return *this;
}

Fleet &Fleet::operator=(Fleet &&other) noexcept {
    if (this != &other) {
        clear();
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

Fleet::~Fleet() {
    clear();
    delete[] data_;
    data_ = nullptr;
}

void Fleet::swap(Fleet &other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

void Fleet::grow() {
    std::size_t new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
    Transport **new_data = new Transport *[new_capacity];
    for (std::size_t i = 0; i < size_; ++i) {
        new_data[i] = data_[i];
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
}

bool Fleet::add(Transport *t) {
    if (t == nullptr) {
        return false;
    }
    if (size_ == capacity_) {
        grow();
    }
    data_[size_] = t;
    ++size_;
    return true;
}

bool Fleet::remove(std::size_t index) {
    if (index >= size_) {
        return false;
    }
    delete data_[index];
    for (std::size_t i = index; i + 1 < size_; ++i) {
        data_[i] = data_[i + 1];
    }
    --size_;
    return true;
}

void Fleet::clear() {
    for (std::size_t i = 0; i < size_; ++i) {
        delete data_[i];
    }
    size_ = 0;
}

std::size_t Fleet::size() const {
    return size_;
}

bool Fleet::empty() const {
    return size_ == 0;
}

Transport *Fleet::operator[](std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Fleet: index out of range");
    }
    return data_[index];
}

const Transport *Fleet::operator[](std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Fleet: index out of range");
    }
    return data_[index];
}

double Fleet::total_metric() const {
    double total = 0.0;
    for (std::size_t i = 0; i < size_; ++i) {
        total += data_[i]->metric();
    }
    return total;
}

const Transport *Fleet::find_max() const {
    if (size_ == 0) {
        return nullptr;
    }
    const Transport *best = data_[0];
    for (std::size_t i = 1; i < size_; ++i) {
        if (data_[i]->metric() > best->metric()) {
            best = data_[i];
        }
    }
    return best;
}
