#include <iostream>
#include <sstream>

#include "car.hpp"
#include "fleet.hpp"
#include "plane.hpp"
#include "train.hpp"

int main() {
    Fleet fleet;
    fleet.add(new Car(4, 600.0, 40.0, false));
    fleet.add(new Train(300, 500.0, 1500.0, 250.0));
    fleet.add(new Plane(180, 3000.0, 9000.0, true));

    Car *read_car = new Car();
    std::istringstream input("5 400 20 1");
    input >> *read_car;
    fleet.add(read_car);

    std::cout << std::boolalpha;
    for (std::size_t i = 0; i < fleet.size(); ++i) {
        std::cout << *fleet[i] << std::endl;
        Car *car = dynamic_cast<Car *>(fleet[i]);
        if (car != nullptr) {
            std::cout << "  isElectric() = " << car->isElectric() << std::endl;
        }
        Train *train = dynamic_cast<Train *>(fleet[i]);
        if (train != nullptr) {
            std::cout << "  isHighSpeed() = " << train->isHighSpeed() << std::endl;
        }
        Plane *plane = dynamic_cast<Plane *>(fleet[i]);
        if (plane != nullptr) {
            std::cout << "  isJet() = " << plane->isJet() << std::endl;
        }
    }

    std::cout << "total metric = " << fleet.total_metric() << std::endl;
    const Transport *best = fleet.find_max();
    if (best != nullptr) {
        std::cout << "max metric: " << *best << std::endl;
    }
    return 0;
}
