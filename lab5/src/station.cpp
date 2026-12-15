#include <stdexcept>
#include <utility>

#include "station.hpp"

int Station::alive_ = 0;

Station::Station(std::string name, std::string line, int flow)
    : name_(std::move(name)), line_(std::move(line)), flow_(flow) {
    if (flow_ < 0) {
        throw std::invalid_argument("Station: flow must be non-negative");
    }
    ++alive_;
}

Station::Station(const Station &other) : name_(other.name_), line_(other.line_), flow_(other.flow_) {
    ++alive_;
}

Station::Station(Station &&other) noexcept
    : name_(std::move(other.name_)), line_(std::move(other.line_)), flow_(other.flow_) {
    ++alive_;
}

Station::~Station() {
    --alive_;
}

const std::string &Station::name() const {
    return name_;
}

const std::string &Station::line() const {
    return line_;
}

int Station::flow() const {
    return flow_;
}

bool Station::operator<(const Station &other) const {
    return flow_ < other.flow_;
}

bool Station::operator==(const Station &other) const {
    return !(*this < other) && !(other < *this);
}

int Station::alive() {
    return alive_;
}

std::ostream &operator<<(std::ostream &out, const Station &s) {
    out << s.name() << " " << s.line() << " " << s.flow();
    return out;
}
