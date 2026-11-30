#include <istream>
#include <ostream>
#include <stdexcept>

#include "plane.hpp"

Plane::Plane() : seats_(0), range_(0.0), fuel_(1.0), jet_(false) {
}

Plane::Plane(int seats, double range, double fuel, bool jet)
    : seats_(seats), range_(range), fuel_(fuel), jet_(jet) {
    if (seats_ < 0 || range_ < 0.0 || fuel_ <= 0.0) {
        throw std::invalid_argument("Plane: invalid parameters");
    }
}

double Plane::metric() const {
    return seats_ * range_ / fuel_;
}

void Plane::print(std::ostream &out) const {
    out << "Plane: seats=" << seats_ << " range=" << range_ << " fuel=" << fuel_ << " jet=" << (jet_ ? 1 : 0)
        << " metric=" << metric();
}

void Plane::read(std::istream &in) {
    int seats = 0;
    double range = 0.0;
    double fuel = 0.0;
    int jet = 0;
    if (!(in >> seats >> range >> fuel >> jet)) {
        return;
    }
    if (seats < 0 || range < 0.0 || fuel <= 0.0) {
        in.setstate(std::ios::failbit);
        return;
    }
    seats_ = seats;
    range_ = range;
    fuel_ = fuel;
    jet_ = jet != 0;
}

Plane *Plane::clone() const {
    return new Plane(*this);
}

bool Plane::isJet() const {
    return jet_;
}
