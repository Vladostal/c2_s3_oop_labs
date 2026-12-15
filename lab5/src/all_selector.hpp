#pragma once
#include "selector.hpp"

class AllSelector : public Selector {
public:
    bool matches(const Station &station) const override;
};
