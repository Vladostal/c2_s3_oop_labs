#include <sstream>
#include <stdexcept>
#include <utility>
#include <gtest/gtest.h>
#include "car.hpp"
#include "fleet.hpp"
#include "plane.hpp"
#include "train.hpp"

TEST(CarTest, Metric) {
    Car c(4, 600.0, 40.0, false);

    EXPECT_DOUBLE_EQ(c.metric(), 60.0);
}

TEST(TrainTest, Metric) {
    Train t(300, 500.0, 1500.0, 250.0);

    EXPECT_DOUBLE_EQ(t.metric(), 100.0);
}

TEST(PlaneTest, Metric) {
    Plane p(180, 3000.0, 9000.0, true);

    EXPECT_DOUBLE_EQ(p.metric(), 60.0);
}

TEST(CarTest, ZeroSeatsGivesZeroMetric) {
    Car c(0, 600.0, 40.0, false);

    EXPECT_DOUBLE_EQ(c.metric(), 0.0);
}

TEST(CarTest, IsElectric) {
    Car electric(4, 400.0, 60.0, true);
    Car petrol(4, 600.0, 40.0, false);

    EXPECT_TRUE(electric.isElectric());
    EXPECT_FALSE(petrol.isElectric());
}

TEST(TrainTest, IsHighSpeed) {
    Train slow(300, 500.0, 1500.0, 200.0);
    Train fast(300, 500.0, 1500.0, 201.0);

    EXPECT_FALSE(slow.isHighSpeed());
    EXPECT_TRUE(fast.isHighSpeed());
}

TEST(PlaneTest, IsJet) {
    Plane jet(180, 3000.0, 9000.0, true);
    Plane prop(70, 1500.0, 3000.0, false);

    EXPECT_TRUE(jet.isJet());
    EXPECT_FALSE(prop.isJet());
}

TEST(CarTest_Throw, InvalidParameters) {
    EXPECT_THROW(Car(-1, 600.0, 40.0, false), std::invalid_argument);
    EXPECT_THROW(Car(4, -1.0, 40.0, false), std::invalid_argument);
    EXPECT_THROW(Car(4, 600.0, 0.0, false), std::invalid_argument);
}

TEST(TrainTest_Throw, InvalidParameters) {
    EXPECT_THROW(Train(300, 500.0, 0.0, 250.0), std::invalid_argument);
    EXPECT_THROW(Train(300, 500.0, 1500.0, -1.0), std::invalid_argument);
}

TEST(PlaneTest_Throw, InvalidParameters) {
    EXPECT_THROW(Plane(-5, 3000.0, 9000.0, true), std::invalid_argument);
    EXPECT_THROW(Plane(180, 3000.0, -1.0, true), std::invalid_argument);
}

TEST(DynamicCastTest, RightType) {
    Train t(300, 500.0, 1500.0, 250.0);
    Transport *base = &t;

    EXPECT_NE(dynamic_cast<Train *>(base), nullptr);
}

TEST(DynamicCastTest_Fail, WrongType) {
    Train t(300, 500.0, 1500.0, 250.0);
    Transport *base = &t;

    EXPECT_EQ(dynamic_cast<Car *>(base), nullptr);
    EXPECT_EQ(dynamic_cast<Plane *>(base), nullptr);
}

TEST(TransportTest, PrintContainsNameAndFields) {
    Car c(4, 600.0, 40.0, false);
    std::ostringstream out;
    out << c;

    EXPECT_EQ(out.str(), "Car: seats=4 range=600 fuel=40 electric=0 metric=60");
}

TEST(TransportTest, PrintThroughBaseReference) {
    Plane p(180, 3000.0, 9000.0, true);
    const Transport &base = p;
    std::ostringstream out;
    out << base;

    EXPECT_EQ(out.str(), "Plane: seats=180 range=3000 fuel=9000 jet=1 metric=60");
}

TEST(TransportTest, ReadFromString) {
    Train t;
    std::istringstream in("300 500 1500 250");
    in >> t;

    EXPECT_FALSE(in.fail());
    EXPECT_DOUBLE_EQ(t.metric(), 100.0);
    EXPECT_TRUE(t.isHighSpeed());
}

TEST(TransportTest, ReadNormalizesBool) {
    Car c;
    std::istringstream in("4 600 40 5");
    in >> c;

    EXPECT_TRUE(c.isElectric());
    EXPECT_DOUBLE_EQ(c.metric(), 60.0);
}

TEST(TransportTest_Fail, ReadInvalidKeepsObject) {
    Plane p(180, 3000.0, 9000.0, true);
    std::istringstream in("180 3000 0 1");
    in >> p;

    EXPECT_TRUE(in.fail());
    EXPECT_DOUBLE_EQ(p.metric(), 60.0);
}

TEST(TransportTest_Fail, ReadNotNumbers) {
    Car c;
    std::istringstream in("four 600 40 0");
    in >> c;

    EXPECT_TRUE(in.fail());
    EXPECT_DOUBLE_EQ(c.metric(), 0.0);
}

TEST(TransportTest, EqualByMetric) {
    Car c(4, 600.0, 40.0, false);
    Plane p(180, 3000.0, 9000.0, true);
    Train t(300, 500.0, 1500.0, 250.0);

    EXPECT_TRUE(c == p);
    EXPECT_FALSE(c == t);
    EXPECT_TRUE(c != t);
}

TEST(TransportTest, CastToDouble) {
    Train t(300, 500.0, 1500.0, 250.0);
    const Transport &base = t;

    EXPECT_DOUBLE_EQ(static_cast<double>(base), 100.0);
}

TEST(TransportTest, DeleteThroughBasePointer) {
    Transport *t = new Train(300, 500.0, 1500.0, 250.0);
    Transport *copy = t->clone();

    EXPECT_NE(dynamic_cast<Train *>(copy), nullptr);
    EXPECT_TRUE(*t == *copy);
    delete t;
    delete copy;
}

TEST(FleetTest, EmptyFleet) {
    Fleet f;

    EXPECT_EQ(f.size(), 0u);
    EXPECT_TRUE(f.empty());
    EXPECT_DOUBLE_EQ(f.total_metric(), 0.0);
}

TEST(FleetTest, TotalMetric) {
    Fleet f;
    f.add(new Car(4, 600.0, 40.0, false));
    f.add(new Train(300, 500.0, 1500.0, 250.0));
    f.add(new Plane(180, 3000.0, 9000.0, true));

    EXPECT_EQ(f.size(), 3u);
    EXPECT_DOUBLE_EQ(f.total_metric(), 220.0);
}

TEST(FleetTest_Fail, AddNullptr) {
    Fleet f;

    EXPECT_FALSE(f.add(nullptr));
    EXPECT_TRUE(f.empty());
}

TEST(FleetTest, RemoveKeepsOrder) {
    Fleet f;
    f.add(new Car(4, 600.0, 40.0, false));
    f.add(new Train(300, 500.0, 1500.0, 250.0));
    f.add(new Plane(180, 3000.0, 9000.0, true));

    EXPECT_TRUE(f.remove(0));
    EXPECT_EQ(f.size(), 2u);
    EXPECT_NE(dynamic_cast<Train *>(f[0]), nullptr);
    EXPECT_NE(dynamic_cast<Plane *>(f[1]), nullptr);
}

TEST(FleetTest_Fail, RemoveOutOfRange) {
    Fleet f;
    f.add(new Car(4, 600.0, 40.0, false));

    EXPECT_FALSE(f.remove(1));
    EXPECT_EQ(f.size(), 1u);
}

TEST(FleetTest_Throw, IndexOutOfRange) {
    Fleet f;

    EXPECT_THROW(f[0], std::out_of_range);
}

TEST(FleetTest, TypeSpecificThroughDynamicCast) {
    Fleet f;
    f.add(new Car(4, 400.0, 60.0, true));
    f.add(new Train(300, 500.0, 1500.0, 250.0));
    f.add(new Plane(180, 3000.0, 9000.0, true));

    Car *car = dynamic_cast<Car *>(f[0]);
    Train *train = dynamic_cast<Train *>(f[1]);
    Plane *plane = dynamic_cast<Plane *>(f[2]);
    ASSERT_NE(car, nullptr);
    ASSERT_NE(train, nullptr);
    ASSERT_NE(plane, nullptr);
    EXPECT_TRUE(car->isElectric());
    EXPECT_TRUE(train->isHighSpeed());
    EXPECT_TRUE(plane->isJet());
}

TEST(FleetTest, CopyIsDeep) {
    Fleet a;
    a.add(new Car(4, 600.0, 40.0, false));
    a.add(new Train(300, 500.0, 1500.0, 250.0));
    Fleet b(a);
    b.remove(0);

    EXPECT_EQ(a.size(), 2u);
    EXPECT_EQ(b.size(), 1u);
    EXPECT_NE(a[1], b[0]);
    EXPECT_NE(dynamic_cast<Train *>(b[0]), nullptr);
}

TEST(FleetTest, CopyAssign) {
    Fleet a;
    a.add(new Car(4, 600.0, 40.0, false));
    Fleet b;
    b.add(new Plane(180, 3000.0, 9000.0, true));
    b.add(new Train(300, 500.0, 1500.0, 250.0));
    b = a;

    EXPECT_EQ(b.size(), 1u);
    EXPECT_NE(a[0], b[0]);
    EXPECT_DOUBLE_EQ(b.total_metric(), 60.0);
}

TEST(FleetTest, MoveLeavesSourceEmpty) {
    Fleet a;
    a.add(new Car(4, 600.0, 40.0, false));
    Fleet b(std::move(a));
    Fleet c;
    c.add(new Train(300, 500.0, 1500.0, 250.0));
    c = std::move(b);

    EXPECT_TRUE(a.empty());
    EXPECT_TRUE(b.empty());
    EXPECT_EQ(c.size(), 1u);
    EXPECT_NE(dynamic_cast<Car *>(c[0]), nullptr);
}

TEST(FleetFindMaxTest, ReturnsMaxMetric) {
    Fleet f;
    f.add(new Car(4, 600.0, 40.0, false));
    f.add(new Train(300, 500.0, 1500.0, 250.0));
    f.add(new Plane(180, 3000.0, 9000.0, true));
    const Transport *best = f.find_max();

    ASSERT_NE(best, nullptr);
    EXPECT_NE(dynamic_cast<const Train *>(best), nullptr);
    EXPECT_DOUBLE_EQ(best->metric(), 100.0);
}

TEST(FleetFindMaxTest, EqualMaxReturnsFirst) {
    Fleet f;
    f.add(new Car(0, 600.0, 40.0, false));
    f.add(new Car(4, 600.0, 40.0, false));
    f.add(new Plane(180, 3000.0, 9000.0, true));

    EXPECT_EQ(f.find_max(), f[1]);
}

TEST(FleetFindMaxTest_Fail, EmptyFleetReturnsNullptr) {
    Fleet f;

    EXPECT_EQ(f.find_max(), nullptr);
}
