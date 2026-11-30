#pragma once
#include <iostream>

#include "transport.hpp"

class Train : public Transport {
public:
    Train();

    Train(int seats, double range, double energy, double speed);

    double metric() const override;

    void print(std::ostream &out) const override;

    void read(std::istream &in) override;

    Train *clone() const override;

    bool isHighSpeed() const;

private:
    int seats_;
    double range_;
    double energy_;
    double speed_;
};
