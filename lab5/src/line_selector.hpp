#pragma once
#include <string>

#include "selector.hpp"

class LineSelector : public Selector {
public:
    explicit LineSelector(std::string line);

    bool matches(const Station &station) const override;

private:
    std::string line_;
};
