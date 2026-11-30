#pragma once
#include <iostream>

#include "transport.hpp"

class Car : public Transport {
public:
    Car();

    Car(int seats, double range, double fuel, bool electric);

    double metric() const override;

    void print(std::ostream &out) const override;

    void read(std::istream &in) override;

    Car *clone() const override;

    bool isElectric() const;

private:
    int seats_;
    double range_;
    double fuel_;
    bool electric_;
};
