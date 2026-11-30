#include <istream>
#include <ostream>
#include <stdexcept>

#include "car.hpp"

Car::Car() : seats_(0), range_(0.0), fuel_(1.0), electric_(false) {
}

Car::Car(int seats, double range, double fuel, bool electric)
    : seats_(seats), range_(range), fuel_(fuel), electric_(electric) {
    if (seats_ < 0 || range_ < 0.0 || fuel_ <= 0.0) {
        throw std::invalid_argument("Car: invalid parameters");
    }
}

double Car::metric() const {
    return seats_ * range_ / fuel_;
}

void Car::print(std::ostream &out) const {
    out << "Car: seats=" << seats_ << " range=" << range_ << " fuel=" << fuel_ << " electric=" << (electric_ ? 1 : 0)
        << " metric=" << metric();
}

void Car::read(std::istream &in) {
    int seats = 0;
    double range = 0.0;
    double fuel = 0.0;
    int electric = 0;
    if (!(in >> seats >> range >> fuel >> electric)) {
        return;
    }
    if (seats < 0 || range < 0.0 || fuel <= 0.0) {
        in.setstate(std::ios::failbit);
        return;
    }
    seats_ = seats;
    range_ = range;
    fuel_ = fuel;
    electric_ = electric != 0;
}

Car *Car::clone() const {
    return new Car(*this);
}

bool Car::isElectric() const {
    return electric_;
}
