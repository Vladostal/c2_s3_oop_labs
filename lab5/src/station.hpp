#pragma once
#include <iostream>
#include <string>

class Station {
public:
    Station(std::string name, std::string line, int flow);

    Station(const Station &other);

    Station(Station &&other) noexcept;

    Station &operator=(const Station &other) = delete;

    Station &operator=(Station &&other) = delete;

    ~Station();

    const std::string &name() const;

    const std::string &line() const;

    int flow() const;

    bool operator<(const Station &other) const;

    bool operator==(const Station &other) const;

    static int alive();

private:
    std::string name_;
    std::string line_;
    int flow_;

    static int alive_;
};

std::ostream &operator<<(std::ostream &out, const Station &s);
