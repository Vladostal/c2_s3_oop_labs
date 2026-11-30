#pragma once
#include <iostream>

class Transport {
public:
    virtual ~Transport() = default;

    virtual double metric() const = 0;

    virtual void print(std::ostream &out) const = 0;

    virtual void read(std::istream &in) = 0;

    virtual Transport *clone() const = 0;

    explicit operator double() const;

    bool operator==(const Transport &other) const;

protected:
    Transport() = default;

    Transport(const Transport &other) = default;

    Transport &operator=(const Transport &other) = default;
};

std::ostream &operator<<(std::ostream &out, const Transport &t);

std::istream &operator>>(std::istream &in, Transport &t);
