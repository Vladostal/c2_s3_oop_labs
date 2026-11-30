#pragma once
#include <iostream>

#include "transport.hpp"

class Plane : public Transport {
public:
    Plane();

    Plane(int seats, double range, double fuel, bool jet);

    double metric() const override;

    void print(std::ostream &out) const override;

    void read(std::istream &in) override;

    Plane *clone() const override;

    bool isJet() const;

private:
    int seats_;
    double range_;
    double fuel_;
    bool jet_;
};
