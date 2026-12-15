#include <stdexcept>
#include <utility>

#include "selection.hpp"

Selection::Selection() : data_(nullptr), size_(0), capacity_(0) {
}

Selection::Selection(const Selection &other)
    : data_(std::make_unique<std::weak_ptr<Station>[]>(other.capacity_)), size_(other.size_),
      capacity_(other.capacity_) {
    for (std::size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
    }
}

Selection::Selection(Selection &&other) noexcept
    : data_(std::move(other.data_)), size_(other.size_), capacity_(other.capacity_) {
    other.size_ = 0;
    other.capacity_ = 0;
}

Selection &Selection::operator=(const Selection &other) {
    if (this != &other) {
        auto new_data = std::make_unique<std::weak_ptr<Station>[]>(other.capacity_);
        for (std::size_t i = 0; i < other.size_; ++i) {
            new_data[i] = other.data_[i];
        }
        data_ = std::move(new_data);
        size_ = other.size_;
        capacity_ = other.capacity_;
    }
    return *this;
}

Selection &Selection::operator=(Selection &&other) noexcept {
    if (this != &other) {
        data_ = std::move(other.data_);
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

Selection::~Selection() = default;

void Selection::push_back(std::weak_ptr<Station> item) {
    if (size_ == capacity_) {
        std::size_t new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
        auto new_data = std::make_unique<std::weak_ptr<Station>[]>(new_capacity);
        for (std::size_t i = 0; i < size_; ++i) {
            new_data[i] = std::move(data_[i]);
        }
        data_ = std::move(new_data);
        capacity_ = new_capacity;
    }
    data_[size_] = std::move(item);
    ++size_;
}

std::size_t Selection::size() const {
    return size_;
}

std::size_t Selection::capacity() const {
    return capacity_;
}

bool Selection::empty() const {
    return size_ == 0;
}

std::size_t Selection::expired_count() const {
    std::size_t count = 0;
    for (std::size_t i = 0; i < size_; ++i) {
        if (data_[i].expired()) {
            ++count;
        }
    }
    return count;
}

const std::weak_ptr<Station> &Selection::operator[](std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Selection: index out of range");
    }
    return data_[index];
}

std::ostream &operator<<(std::ostream &out, const Selection &selection) {
    out << selection.size() << std::endl;
    for (std::size_t i = 0; i < selection.size(); ++i) {
        std::shared_ptr<Station> station = selection[i].lock();
        if (station != nullptr) {
            out << *station << std::endl;
        } else {
            out << "expired" << std::endl;
        }
    }
    return out;
}
