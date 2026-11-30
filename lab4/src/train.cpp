#include <istream>
#include <ostream>
#include <stdexcept>

#include "train.hpp"

Train::Train() : seats_(0), range_(0.0), energy_(1.0), speed_(0.0) {
}

Train::Train(int seats, double range, double energy, double speed)
    : seats_(seats), range_(range), energy_(energy), speed_(speed) {
    if (seats_ < 0 || range_ < 0.0 || energy_ <= 0.0 || speed_ < 0.0) {
        throw std::invalid_argument("Train: invalid parameters");
    }
}

double Train::metric() const {
    return seats_ * range_ / energy_;
}

void Train::print(std::ostream &out) const {
    out << "Train: seats=" << seats_ << " range=" << range_ << " energy=" << energy_ << " speed=" << speed_
        << " metric=" << metric();
}

void Train::read(std::istream &in) {
    int seats = 0;
    double range = 0.0;
    double energy = 0.0;
    double speed = 0.0;
    if (!(in >> seats >> range >> energy >> speed)) {
        return;
    }
    if (seats < 0 || range < 0.0 || energy <= 0.0 || speed < 0.0) {
        in.setstate(std::ios::failbit);
        return;
    }
    seats_ = seats;
    range_ = range;
    energy_ = energy;
    speed_ = speed;
}

Train *Train::clone() const {
    return new Train(*this);
}

bool Train::isHighSpeed() const {
    return speed_ > 200.0;
}
