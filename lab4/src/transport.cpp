#include <cmath>
#include <istream>
#include <ostream>

#include "transport.hpp"

Transport::operator double() const {
    return metric();
}

bool Transport::operator==(const Transport &other) const {
    return std::fabs(metric() - other.metric()) < 1e-6;
}

std::ostream &operator<<(std::ostream &out, const Transport &t) {
    t.print(out);
    return out;
}

std::istream &operator>>(std::istream &in, Transport &t) {
    t.read(in);
    return in;
}
