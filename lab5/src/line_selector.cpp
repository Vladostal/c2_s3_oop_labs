#include <utility>

#include "line_selector.hpp"

LineSelector::LineSelector(std::string line) : line_(std::move(line)) {
}

bool LineSelector::matches(const Station &station) const {
    return station.line() == line_;
}
