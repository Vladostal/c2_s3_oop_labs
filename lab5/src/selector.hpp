#pragma once
#include "station.hpp"

class Selector {
public:
    virtual ~Selector() = default;

    virtual bool matches(const Station &station) const = 0;

protected:
    Selector() = default;

    Selector(const Selector &other) = default;

    Selector &operator=(const Selector &other) = default;
};
