#pragma once
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "records.hpp"

class Criterion {
public:
    virtual ~Criterion() = default;

    virtual bool matches(const LoanRecord &record) const = 0;

protected:
    Criterion() = default;

    Criterion(const Criterion &other) = default;

    Criterion &operator=(const Criterion &other) = default;
};

class YearCriterion : public Criterion {
public:
    explicit YearCriterion(const std::string &value);

    bool matches(const LoanRecord &record) const override;

private:
    int year_;
};

class AuthorCriterion : public Criterion {
public:
    explicit AuthorCriterion(std::string author);

    bool matches(const LoanRecord &record) const override;

private:
    std::string author_;
};

class CriterionRegistry {
public:
    using Creator = std::function<std::unique_ptr<Criterion>(const std::string &)>;

    template <class T>
    void add(const std::string &name) {
        creators_[name] = [](const std::string &value) { return std::make_unique<T>(value); };
    }

    std::unique_ptr<Criterion> create(const std::string &name, const std::string &value) const;

    std::vector<std::string> names() const;

private:
    std::map<std::string, Creator> creators_;
};
